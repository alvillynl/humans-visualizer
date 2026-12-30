#!/usr/bin/env python3
import os
import sys
import subprocess
import shutil

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
BUILD_DIR = os.path.join(ROOT, 'build')
DIST_DIR = os.path.join(ROOT, 'dist')
WEB_DIR = os.path.join(ROOT, 'web')

def run(cmd, cwd=None):
    print(f"\n→ {' '.join(cmd)}")
    result = subprocess.run(cmd, cwd=cwd)
    if result.returncode != 0:
        print(f"Error: command finished with code {result.returncode}")
        sys.exit(1)

def main():
    if os.path.exists(BUILD_DIR):
        shutil.rmtree(BUILD_DIR)
    os.makedirs(BUILD_DIR, exist_ok=True)
    os.makedirs(DIST_DIR, exist_ok=True)
    
    toolchain = os.path.join(ROOT, 'cmake', 'WasmToolchain.cmake')
    run([
        'cmake', 
        '-G', 'Ninja',
        f'-DCMAKE_TOOLCHAIN_FILE={toolchain}',
        '-DCMAKE_BUILD_TYPE=Release',
        '-S', ROOT,
        '-B', BUILD_DIR
    ])
    
    run(['cmake', '--build', BUILD_DIR, '--config', 'Release'])
    
    for fname in os.listdir(WEB_DIR):
        src = os.path.join(WEB_DIR, fname)
        dst = os.path.join(DIST_DIR, fname)
        if os.path.isfile(src):
            shutil.copy2(src, dst)
            print(f"Copped: {fname}")
    
    print("\nBuild complete!")
    print(f"Artefacts in: {DIST_DIR}")

if __name__ == '__main__':
    main()
