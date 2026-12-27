gcc -O3 -march=native -ffast-math -fopenmp -shared -fPIC r.c -o k.lib -lm 2>&1 | grep -i error
true
