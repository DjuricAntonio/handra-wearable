#!/usr/bin/env python3
"""Salva in CSV quello che una scheda stampa sulla seriale, con il timestamp del computer.

Uso (Mac o Raspberry Pi):
    python3 tools/serial_logger.py --list
    python3 tools/serial_logger.py /dev/cu.usbserial-110 -o logs/bno055.csv
    python3 tools/serial_logger.py /dev/cu.usbserial-110 -b 921600 -o logs/emg.csv
Ctrl+C per fermare.
"""
import argparse
import os
import sys
import time

try:
    import serial
    from serial.tools import list_ports
except ImportError:
    sys.exit("Manca pyserial: pip3 install pyserial")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("port", nargs="?", help="porta seriale, es. /dev/cu.usbmodem1101")
    ap.add_argument("-b", "--baud", type=int, default=115200)
    ap.add_argument("-o", "--out", default=None, help="file CSV di uscita")
    ap.add_argument("--list", action="store_true", help="elenca le porte e esci")
    a = ap.parse_args()

    if a.list or not a.port:
        for p in list_ports.comports():
            print(f"{p.device:32} {p.description}")
        return

    out = a.out or time.strftime("logs/log_%Y%m%d_%H%M%S.csv")
    os.makedirs(os.path.dirname(out) or ".", exist_ok=True)
    n = 0
    with serial.Serial(a.port, a.baud, timeout=1) as s, open(out, "w") as f:
        print(f"Registro {a.port} @ {a.baud} -> {out}  (Ctrl+C per fermare)")
        try:
            while True:
                line = s.readline().decode(errors="replace").strip()
                if not line:
                    continue
                f.write(f"{time.time_ns()},{line}\n")
                n += 1
                if n % 200 == 0:
                    f.flush()
                    print(f"\r{n} righe", end="", flush=True)
        except KeyboardInterrupt:
            pass
    print(f"\nSalvate {n} righe in {out}")


if __name__ == "__main__":
    main()
