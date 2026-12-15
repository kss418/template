"""Update VS Code user snippets from kss418/template master."""

import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

REPO = "https://github.com/kss418/template.git"


def default_dir():
    if sys.platform == "win32":
        config = Path(os.environ["APPDATA"])
    elif sys.platform == "darwin":
        config = Path.home() / "Library/Application Support"
    else:
        config = Path(os.environ.get("XDG_CONFIG_HOME") or Path.home() / ".config")
    return config / "Code/User/snippets"


def sync(source, target, dry_run):
    files = sorted(source.glob("*.code-snippets"))
    if not files or any(p.is_symlink() or not p.is_file() for p in files):
        raise ValueError("원본 스니펫 파일을 확인할 수 없습니다.")

    changes, existing = [], []
    for src in files:
        dst = target / src.name
        if dst.is_symlink():
            raise ValueError(f"심볼릭 링크는 덮어쓰지 않습니다: {dst}")
        if dst.exists():
            if src.read_bytes() == dst.read_bytes():
                continue
            existing.append(dst)
        changes.append(src)

    print(f"추가 {len(changes) - len(existing)}, 변경 {len(existing)}, 동일 {len(files) - len(changes)}")
    if dry_run:
        for src in changes:
            print(src.name)
        return
    if not changes:
        return

    target.mkdir(parents=True, exist_ok=True)
    if existing:
        backup = Path(tempfile.mkdtemp(prefix="snippets-backup-", dir=target.parent))
        print(f"기존 파일 백업: {backup}")
        for dst in existing:
            shutil.copy2(dst, backup / dst.name)

    with tempfile.TemporaryDirectory(dir=target) as staging:
        for src in changes:
            tmp = Path(staging) / src.name
            shutil.copyfile(src, tmp)
            tmp.replace(target / src.name)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--dir", type=Path, help="VS Code snippets 폴더 경로")
    parser.add_argument("--dry-run", action="store_true", help="변경할 파일만 표시")
    args = parser.parse_args()
    target = (args.dir or default_dir()).expanduser().resolve()
    print(f"대상 폴더: {target}", flush=True)
    if not shutil.which("git"):
        sys.exit("Git을 설치한 뒤 다시 실행하세요.")
    with tempfile.TemporaryDirectory() as tmp:
        subprocess.run(["git", "clone", "--quiet", "--depth=1", "--branch=master",
                        "--no-checkout", REPO, tmp], check=True)
        subprocess.run(["git", "-C", tmp, "checkout", "HEAD", "--", "snippets"], check=True)
        sync(Path(tmp) / "snippets", target, args.dry_run)


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        sys.exit(f"동기화 실패: {error}")
