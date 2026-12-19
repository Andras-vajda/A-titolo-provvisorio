################################################################################
##
## Esempio di generazione di sistemi tripli di Steiner ciclici da LUT
## ** Metodo ciclico Heffter-Peltesohn **
##
## Genera STS(v) con 7 <= v <= 99, v = 6n +1 oppure v = 6n+3
##
################################################################################

# Usa gli stessi sorgenti del capitolo anche da Visual Studio.
from pathlib import Path
import runpy
import sys

if __name__ == "__main__":
    sorgenti = Path(__file__).resolve().parents[2] / "Python"
    sys.path.insert(0, str(sorgenti))
    runpy.run_path(str(sorgenti / "STSC_LUT.py"), run_name="__main__")
