mkdir cd_root
cd cd_root
rm 1ST_READ.BIN
cd ..
make clean
rm game.bin
rm game.cdi
rm IP.BIN
make
make dist
elf2bin game.elf
scramble game.bin cd_root/1ST_READ.BIN
rm IP.BIN
makeip IP.BIN
makedisc game.cdi cd_root IP.BIN game
#browse
