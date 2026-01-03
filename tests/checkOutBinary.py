
import subprocess
from pathlib import Path

pathToAssembler = "C:/Program Files/NASM/nasm"

assetsDir = Path("C:/Users/sahar/Projects/c_perf_course/assets")
outDir = Path("C:/Users/sahar/Projects/c_perf_course/tests/outdir")

cmpBinTool = "fc.exe"

pathToDisAssem = "C:/Users/sahar/Projects/c_perf_course/build/source/main.exe"

for file_path in assetsDir.glob('./*.asm'):
    file_name = Path(file_path).stem
    out_file = outDir.joinpath(file_name).with_suffix(".exe")
    subprocess.run([pathToAssembler, file_path, "-o", out_file])

for file_path in outDir.glob('./*[!.out].exe'):
    file_name_without_ext = Path(file_path).stem
    out_file_name = Path(file_name_without_ext).with_suffix(".out.asm")
    infile = open(file_path, 'r')
    outfile = open(out_file_name, 'w')
    subprocess.run([pathToDisAssem], stdin=infile, stdout=outfile)

for file_path in outDir.glob('./*.out.asm'):
    file_name = Path(file_path).stem
    out_file = outDir.joinpath(file_name).with_suffix(".exe")
    subprocess.run([pathToAssembler, file_path, "-o", out_file])

for file_path in outDir.glob('./*.out.exe'):
    file_name_out = Path(file_path).stem
    file_name = Path(file_name_out).stem
    file_name_ext = Path(file_name).with_suffix(".in.exe")
    if (Path(file_name_ext).exists):
        subprocess.run([cmpBinTool, file_path, file_name_ext], shell=True)