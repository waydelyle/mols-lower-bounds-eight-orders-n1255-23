#!/usr/bin/env python3
"""Hostile negative-control suite for verify and decode (active even under -DNDEBUG)."""
from pathlib import Path
import subprocess
import sys
import tempfile


def run_verify(verify_bin: str, buf: bytes, n: int, k: int, name: str, expected: str) -> None:
    p = subprocess.run(
        [verify_bin, "/dev/stdin", str(n), str(k)],
        input=buf,
        capture_output=True,
    )
    stderr = p.stderr.decode(errors="replace").strip()
    if p.returncode != 1 or not stderr.startswith("REJECT " + expected):
        raise AssertionError(
            f"verify control '{name}' failed: rc={p.returncode} stderr={stderr!r}"
        )
    print(f"REJECT_OK verify [{name}]: {stderr}")


def run_decode_fail(decode_bin: str, pbd_text: str, name: str, expected: str) -> None:
    with tempfile.NamedTemporaryFile("w", suffix=".pbd", delete=False) as tf:
        tf.write(pbd_text)
        tf_path = Path(tf.name)
    try:
        p = subprocess.run([decode_bin, str(tf_path)], capture_output=True)
        stderr = p.stderr.decode(errors="replace").strip()
        if p.returncode != 1 or not stderr.startswith("REJECT decode: " + expected):
            raise AssertionError(
                f"decode control '{name}' failed: rc={p.returncode} stderr={stderr!r}"
            )
        print(f"REJECT_OK decode [{name}]: {stderr}")
    finally:
        tf_path.unlink(missing_ok=True)


def main() -> None:
    if len(sys.argv) != 5:
        sys.exit("usage: edge_tests.py verify_bin decode_bin control_bin control_pbd")
    verify_bin, decode_bin, control_bin, control_pbd = sys.argv[1:5]

    raw = Path(control_bin).read_bytes()
    off = raw.index(10) + 1
    body = raw[off:]

    # 1. Hostile dense-square controls on tight n=9, k=8 control
    run_verify(verify_bin, b"9 7\n" + body, 9, 8, "header mismatch", "header")
    run_verify(verify_bin, raw[:-1], 9, 8, "truncated payload", "truncated")
    run_verify(verify_bin, raw + b"\x00", 9, 8, "trailing byte", "trailing")
    run_verify(verify_bin, raw[:-2] + b"\x09\x00", 9, 8, "out-of-range symbol", "alphabet")
    run_verify(verify_bin, raw[:-2] + raw[-4:-2], 9, 8, "corrupted cell (row Latin)", "Latin")
    run_verify(
        verify_bin,
        raw[:off] + body[2:18] + body[:2] + body[18:],
        9,
        8,
        "swapped entries (col Latin)",
        "Latin",
    )
    run_verify(
        verify_bin,
        raw[:-162] + body[-324:-162],
        9,
        8,
        "duplicated square (orthogonality)",
        "orthogonality",
    )
    # Latin-preserving row swap in square 0 only
    neg = bytearray(raw)
    neg[off : off + 36] = neg[off + 18 : off + 36] + neg[off : off + 18]
    run_verify(
        verify_bin,
        bytes(neg),
        9,
        8,
        "Latin-preserving row transposition",
        "orthogonality",
    )

    # 2. Hostile .pbd decoder controls verifying runtime checks survive -DNDEBUG
    pbd_ok = Path(control_pbd).read_text()
    run_decode_fail(decode_bin, "9 8 1 1\n", "truncated template", "truncated")
    run_decode_fail(decode_bin, pbd_ok + "\n999\n", "trailing token", "trailing")
    # Drop last point label from block to trigger incomplete PBD / duplicate / out-of-range
    tokens = pbd_ok.split()
    bad_dup = tokens[:-1] + [tokens[-2]]
    run_decode_fail(
        decode_bin,
        " ".join(bad_dup) + "\n",
        "duplicate point / double pair coverage",
        "ordered pair",
    )
    bad_range = tokens[:-1] + ["99"]
    run_decode_fail(decode_bin, " ".join(bad_range) + "\n", "point out of range", "block point")

    print("ALL_HOSTILE_CONTROLS_REJECTED (12/12)")


if __name__ == "__main__":
    main()
