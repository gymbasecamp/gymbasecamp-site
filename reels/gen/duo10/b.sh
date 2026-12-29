gcc -O3 -march=native -ffast-math -fopenmp -shared -fPIC k.c -o k.lib -lm 2>&1 | grep -i error
true
