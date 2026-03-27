#include <stdio.h>
#include <omp.h>
#include <stdlib.h>

static long num_pasos = 1900000000;
double paso;

double run_benchmark(int num_threads) {
    double pi = 0.0;
    double* sum = (double*)malloc(num_threads * sizeof(double));
    paso = 1.0 / (double)num_pasos;
    
    omp_set_num_threads(num_threads);
    const double ST = omp_get_wtime();
    
    #pragma omp parallel
    {
        int i, id, nthrds;
        double x;
        id = omp_get_thread_num();
        nthrds = omp_get_num_threads();
        
        for (i = id, sum[id] = 0.0; i < num_pasos; i = i + nthrds) {
            x = (i + 0.5) * paso;
            sum[id] += 4.0 / (1.0 + x * x);
        }
    }
    
    for (int i = 0; i < num_threads; i++) {
        pi += sum[i] * paso;
    }
    
    const double STOP = omp_get_wtime();
    free(sum);
    return STOP - ST;
}

int main() {
    printf("Threads,Time\n");
    // Escaneo de 10 en 10 hasta 100
    for (int t = 10; t <= 100; t += 10) {
        double t_exec = run_benchmark(t);
        printf("%d,%.6f\n", t, t_exec);
        fflush(stdout);
    }
    return 0;
}
