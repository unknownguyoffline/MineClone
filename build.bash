./compileShaders.bash 
mkdir -p Build 
cd Build 
cmake .. 
make -j12 
cd Game 
mv game ../../
