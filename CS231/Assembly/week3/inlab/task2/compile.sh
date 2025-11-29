nasm -f elf64 ../task1/print_cmplx_soln.asm -o ./print_cmplx.o
objcopy --redefine-sym main=print_main print_cmplx.o
nasm -f elf64 basic_cmplx_arith_soln.asm -o basic_cmplx_arith.o
gcc basic_cmplx_arith.o print_cmplx.o -o basic_cmplx_arith -no-pie
rm *.o