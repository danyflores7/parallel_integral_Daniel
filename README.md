# Reporte: parallel_integral (Escaneo 10-100 Threads)

## 1. Introducción
El presente reporte tiene como objetivo analizar el desempeño de la paralelización mediante **OpenMP** en el cálculo de una integral numérica. Se busca determinar el comportamiento del sistema al incrementar el número de threads desde **10 hasta 100**, evaluando tiempos de ejecución y estabilidad en un procesador de alto rendimiento.

## 2. Metodología
Se implementó un algoritmo en C utilizando la librería `omp.h`. El cálculo consiste en aproximar el valor de $\pi$ mediante la suma de Riemann de la función $f(x) = \frac{4}{1+x^2}$ en el intervalo $[0, 1]$ con **1.9 mil millones ($1.9 \times 10^9$)** de puntos.

La estrategia de paralelización consiste en:
- Dividir los pasos entre los hilos disponibles usando un salto de `nthrds`.
- Cada hilo almacena su suma parcial en una posición específica de un arreglo global `sum[id]` para evitar conflictos de escritura.
- Se realizó un escaneo automático desde **10 hasta 100 hilos**, incrementando de 10 en 10.

## 3. Especificación del Equipo
| Componente | Detalle |
| :--- | :--- |
| **Tipo de Procesador** | Apple M1 Pro |
| **Número de Cores** | 8 |
| **Threads Físicos** | 8 |
| **Frecuencia de Reloj** | 3.22 GHz (Máx variable) |
| **RAM** | 16 GB LPDDR5 |
| **Sistema Operativo** | macOS 15.6 (Sequoia) |

## 4. Resultados

### Tabla de Rendimiento (Escaneo 10-100)
| Threads | Tiempo (segundos) |
| :--- | :--- |
| 10 | 1.585 |
| 20 | 1.548 |
| 30 | 1.373 |
| 40 | 1.358 |
| 50 | 1.315 |
| 60 | 1.278 |
| 70 | 1.361 |
| 80 | 1.267 |
| 90 | 1.458 |
| 100 | 1.220 |

### Evidencia de Carga en Sistema
![Monitor de Sistema](system_monitor.png)

### Gráfica de Tiempos (Tendencia)
![Gráfica de Rendimiento](performance_plot.png)

## 5. Análisis
- **Sobresuscripción masiva**: El equipo cuenta con 8 núcleos físicos, por lo que al ejecutar con 10 o hasta 100 hilos, el procesador debe gestionar una carga de hilos mucho mayor a su capacidad física.
- **Estabilidad de tiempos**: A pesar de que el número de hilos se multiplicó por 10 (de 10 a 100), el tiempo de ejecución se mantuvo relativamente constante entre **1.2 y 1.6 segundos**. Esto demuestra la eficiencia del planificador (scheduler) de macOS al repartir la carga entre los núcleos reales, aunque no se logre una reducción lineal del tiempo por encima de la capacidad de hardware.
- **Rendimiento Máximo**: Se observa que el mejor tiempo en este rango fue con 100 hilos (1.22s), aunque la variabilidad es alta debido a la competencia por los recursos de caché y ejecución.
