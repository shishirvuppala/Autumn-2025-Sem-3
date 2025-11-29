nasm -f elf64 ../task1/print_cmplx_soln.asm -o ./print_cmplx.o
objcopy --redefine-sym main=print_main print_cmplx.o
nasm -f elf64 adv_cmplx_arith_soln.asm -o ./adv_cmplx_arith.o
gcc adv_cmplx_arith.o print_cmplx.o -o adv_cmplx_arith -no-pie
rm *.o