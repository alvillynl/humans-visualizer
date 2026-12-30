#!/usr/bin/env python3
import subprocess
import sys
import os

SCRIPTS_DIR = os.path.dirname(__file__)

def main():
    print("=" * 50)
    print("Step 1: Project build")
    print("=" * 50)
    result = subprocess.run([sys.executable, os.path.join(SCRIPTS_DIR, 'build.py')])
    if result.returncode != 0:
        print("Build error")
        sys.exit(1)
    
    print("\n" + "=" * 50)
    print("Step 2: Starting the server")
    print("=" * 50)
    print("   To stop: Ctrl+C\n")
    
    try:
        subprocess.run([sys.executable, os.path.join(SCRIPTS_DIR, 'server.py')])
    except KeyboardInterrupt:
        print("\nServer stopped")
        sys.exit(0)

if __name__ == '__main__':
    main()
