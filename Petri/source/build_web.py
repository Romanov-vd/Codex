"""Rebuild the local single-file application with Zig 0.13 and Python 3."""
import subprocess,base64,re
from pathlib import Path
import os
os.chdir(Path(__file__).resolve().parent)
def build():
    names=re.findall(r'(?:int|void) (\w+)\(',Path('model.h').read_text())
    subprocess.run(['zig','cc','-target','wasm32-freestanding','-std=c++17','-Oz','-fno-exceptions','-fno-rtti','-nostdlib','-Wl,--no-entry']+['-Wl,--export='+n for n in names]+['model.cpp','-o','model.wasm'],check=True)
    data=base64.b64encode(Path('model.wasm').read_bytes()).decode()
    Path('Petri.html').write_text(Path('ui.html').read_text(encoding="utf-8").replace('@@MODULE@@',data),encoding='utf-8')
if __name__=='__main__':build()
