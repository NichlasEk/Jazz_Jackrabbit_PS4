"""Build the PS4 executable and a private package from a Jazz installation."""
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys
import xml.etree.ElementTree as ET

src = Path(__file__).resolve().parents[2]
root = src.parent
game = Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else root / "data/Jazz"
build = root / "build"
sdk = Path(os.environ.get("OO_PS4_TOOLCHAIN", "/opt/openorbis/OpenOrbis/PS4Toolchain"))
os.environ["OO_PS4_TOOLCHAIN"] = str(sdk)
os.environ.setdefault("DOTNET_BUNDLE_EXTRACT_BASE_DIR", str(build/"pkgtool-cache"))
tools = sdk / "bin/linux"
app = build / "app0"
dist = root / "dist"
content = "IV0000-JAZZ01994_00-OPENJAZZPS400001"
def run(*args, cwd=root):
    subprocess.run(list(map(str, args)), cwd=cwd, check=True)

if not (game / "MENU.000").is_file():
    sys.exit(f"Missing game data in {game}")
run("cmake", "-S", src, "-B", build/"native", "-G", "Ninja",
    "-DCMAKE_TOOLCHAIN_FILE="+str(src/"builds/ps4/toolchain.cmake"), "-DCMAKE_BUILD_TYPE=Release")
run("cmake", "--build", build/"native", "--target", "OpenJazz", "-j8")
for d in ("Jazz", "sce_sys/about", "sce_module"):
    (app/d).mkdir(parents=True, exist_ok=True)
dist.mkdir(exist_ok=True)
def convert(converter):
    run(converter, "-in", build/"native/OpenJazz", "-out", build/"OpenJazz.oelf",
        "--eboot", app/"eboot.bin", "--paid", "0x3800000000000011")


def has_overlapping_loads(path):
    data = path.read_bytes()
    phoff, = struct.unpack_from("<Q", data, 32)
    entsize, count = struct.unpack_from("<HH", data, 54)
    ranges = []
    for i in range(count):
        kind, _, _, addr, _, _, size, _ = struct.unpack_from("<IIQQQQQQ", data, phoff + entsize * i)
        if kind == 1 and size:
            ranges.append((addr, addr + size))
    ranges.sort()
    return any(end > following for (_, end), (following, _) in zip(ranges, ranges[1:]))


convert(tools/"create-fself")
if has_overlapping_loads(build/"OpenJazz.oelf"):
    # The bundled converter can emit duplicate writable PT_LOAD entries for this game.
    run("bash", src/"builds/ps4/build-create-fself.sh")
    converter = build/"create-fself"
    convert(converter)
    if has_overlapping_loads(build/"OpenJazz.oelf"):
        sys.exit("Overlapping PT_LOAD entries in the converted executable")
selected = set()
for p in game.iterdir():
    if p.is_file() and (re.fullmatch(r"\.(?:\d{3}|0SC|0FN|PSM|MUS)", p.suffix.upper())
                        or re.fullmatch(r"MACRO\.[1-4]", p.name.upper())):
        selected.add(p.name)
        shutil.copyfile(p, app/"Jazz"/p.name)
# Index the levels actually shipped, including secret and bonus stages.
rows = []
for name in selected:
    match = re.fullmatch(r"(LEVEL(\d)|BONUSMAP)\.(\d{3})", name.upper())
    if not match:
        continue
    stage, world = match.group(2), int(match.group(3))
    if stage is None:
        rows.append(((1, world, 0), name, f"bonus {world + 1}"))
        continue
    planet = f"world {world:03}"
    planet_file = game / f"PLANET.{world:03}"
    if planet_file.exists():
        header = planet_file.read_bytes()[:64]
        title = header[3:3+header[2]].split(b"\0")[0].decode("ascii", "ignore").strip()
        if title:
            planet = title.lower()
    rows.append(((0, world, int(stage)), name, f"{planet}  {int(stage) + 1}"))
(app/"levels.txt").write_text("".join(f"{name} {label}\n" for _, name, label in sorted(rows)))
for staged in (app/"Jazz").iterdir():
    if staged.is_file() and staged.name not in selected:
        staged.unlink()
for name in ("libc.prx","libSceFios2.prx"):
    shutil.copyfile(sdk/"samples/graphics/sce_module"/name, app/"sce_module"/name)
shutil.copyfile(sdk/"samples/SDL2/sce_sys/about/right.sprx",app/"sce_sys/about/right.sprx")
shutil.copyfile(src/"COPYING", app/"COPYING")
icon = src / "builds/ps4/assets/icon0.png"
expected_ihdr = struct.pack(">IIBBBBB", 512, 512, 8, 2, 0, 0, 0)
if icon.read_bytes()[:29] != b"\x89PNG\r\n\x1a\n\0\0\0\rIHDR" + expected_ihdr:
    sys.exit("icon0.png must be a non-interlaced 512x512 24-bit RGB PNG")
shutil.copyfile(icon, app/"sce_sys/icon0.png")
sfo = app/"sce_sys/param.sfo"
tool = tools/"PkgTool.Core"
sfo.unlink(missing_ok=True)
run(tool,"sfo_new",sfo)
for key,kind,length,value in [
    ("APP_TYPE","Integer",4,1),("APP_VER","Utf8",8,"0.04"),("ATTRIBUTE","Integer",4,0),
    ("CATEGORY","Utf8",4,"gd"),("CONTENT_ID","Utf8",48,content),("DOWNLOAD_DATA_SIZE","Integer",4,0),
    ("SYSTEM_VER","Integer",4,0),("TITLE","Utf8",128,"Jazz Jackrabbit"),("TITLE_ID","Utf8",12,"JAZZ01994"),("VERSION","Utf8",8,"0.04")]:
    run(tool,"sfo_setentry",sfo,key,"--type",kind,"--maxsize",length,"--value",value)
files = sorted(p.relative_to(app) for p in app.rglob("*") if p.is_file() and p.name != "project.gp4")
run(tools/"create-gp4","-out","project.gp4","--content-id="+content,"--files"," ".join(map(str,files)),cwd=app)
tree = ET.parse(app/"project.gp4")
node = tree.find("rootdir")
node.clear()
for folder in sorted({p.parent for p in files}):
    parent = node
    for part in folder.parts:
        child = parent.find(f"dir[@targ_name='{part}']")
        if child is None:
            child = ET.SubElement(parent,"dir",targ_name=part)
        parent = child
tree.write(app/"project.gp4",encoding="utf-8",xml_declaration=True)
run(tool,"pkg_build","project.gp4",dist,cwd=app)
run(tool,"pkg_validate",dist/(content+".pkg"))
os.replace(dist/(content+".pkg"),dist/"OpenJazz-PS4-0.04.pkg")
