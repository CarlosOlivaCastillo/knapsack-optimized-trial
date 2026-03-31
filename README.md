## 📊 Conclusiones del Benchmark

Tras analizar los resultados de mis pruebas de rendimiento, he sacado unas conclusiones muy claras sobre cómo se comportan mis dos implementaciones del algoritmo voraz para la mochila continua:

* **El algoritmo "simple" es el verdadero ganador en rendimiento:** Me he dado cuenta rápidamente de que mi versión bautizada como "simple" aplasta a la "optimizada" en los tiempos de ejecución. Ordenar todo el vector al principio con `std::sort` (que tiene una complejidad de **O(n log n)**) es infinitamente más eficiente que hacer un doble bucle para buscar el máximo en cada iteración (**O(n²)**). A medida que he subido el tamaño de las pruebas (N=500 o N=1000), la versión de búsqueda lineal se ha quedado muy atrás.

* **La "optimización" no era tal en la práctica:** Creí que ahorrarme la ordenación total y buscar solo el elemento que necesitaba en cada momento sería mejor. Sin embargo, esto solo sería cierto en un caso extremo: si la mochila fuera tan diminuta que se llenara con el primer o segundo objeto. En la inmensa mayoría de escenarios, el motor interno de C++ para ordenar es imbatible.

* **El criterio voraz es matemáticamente impecable:** Algo que me ha dado mucha tranquilidad es ver que, sin importar la enorme diferencia en los nanosegundos que han tardado, **ambos algoritmos han devuelto siempre exactamente el mismo valor máximo y el mismo peso**. Esto me demuestra empíricamente que la teoría no falla: el criterio de elegir siempre el objeto con mayor densidad específica (valor/peso) garantiza la solución óptima en el problema fraccionario.

* **Mi veredicto final:** A partir de ahora, me quedo con el enfoque "simple". No solo es muchísimo más rápido, sino que el código es más corto, elegante y fácil de mantener. Si en el futuro me enfrento a un problema con millones de objetos, ya daré el salto a usar una Cola de Prioridad (Max-Heap) o Quickselect, pero para el día a día, ordenar primero y llenar la mochila después es la estrategia perfecta.
