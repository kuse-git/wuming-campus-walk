"""Rebuild the in-game exterior, map, walkable geometry, lettering and index.
Use this before running build.ps1 in a fresh copy of the source archive.
"""
from pathlib import Path
import sys,subprocess,os,shutil,json
base=Path(__file__).resolve().parents[1]
data=base/'game'/'data'
def run(src,*args):
 print('Building',src,flush=True)
 subprocess.run([sys.executable,'-X','utf8',str(base/src),*args],cwd=base,check=True)
if __name__=='__main__':
 os.environ['PYTHONUTF8']='1'
 assert (data/'lighting.wm').is_file() and (base/'survey'/'tree-belt.npz').is_file()
 run('survey/rebuild.py')
 run('survey/bake.py')
 run('tools/export.py','mesh')
 shutil.copyfile(base/'build/survey/bake.png',data/'bake.png')
 run('tools/map.py')
 run('tools/directory.py')
 for name in ['campus.wm','life.wm','library.wm','map.png','campus-signs.png','bake.png']:
  print(name,(data/name).stat().st_size)
 print('World ready. Run build.ps1 release to compile the current landmark list.')

