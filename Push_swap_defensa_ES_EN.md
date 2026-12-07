# Push_swap — Guía de defensa / Defense guide

**42 Barcelona · Rank 01 · felixrod & imelkonj**  
Preparación para la evaluación / Peer-evaluation preparation · 7 diciembre / December 2026

> Documento de estudio, no sustituto del subject ni de la hoja de evaluación. Ambos integrantes deben poder explicar todo el código. Los resultados son pruebas locales, no una nota oficial.
>
> Study guide, not a replacement for the subject or evaluation scale. Both learners must understand the entire codebase. Results are local tests, not an official grade.

## 1. Presentación del proyecto / Project introduction

**ES.** Push_swap ordena enteros únicos con dos stacks y once instrucciones permitidas. A empieza con los números y B vacío. Al terminar, A debe estar ordenado de menor a mayor y B vacío. El objetivo es minimizar las instrucciones emitidas, no demostrar que cada secuencia sea óptima. Hemos implementado tres algoritmos y un selector adaptativo. Trabajamos juntos en diseño, implementación, depuración y pruebas; ambos conocemos el proyecto completo.

**EN.** Push_swap sorts unique integers using two stacks and eleven allowed instructions. A initially contains the input and B is empty. At the end, A must be sorted in ascending order and B must be empty. The goal is to reduce the emitted instructions, not to prove that every sequence is optimal. We implemented three sorting algorithms and an adaptive dispatcher. We worked together on design, implementation, debugging and testing; both of us understand the entire project.

## 2. Arquitectura y estructuras / Architecture and data structures

```text
main → parse_options → parse_numbers → execute_strategy
                                       ├─ simple
                                       ├─ medium
                                       ├─ complex
                                       └─ adaptive → selected strategy
     → stack_clear(A, B) → optional print_bench
```

**ES.** Cada nodo `t_stack` contiene `value`, `index`, `prev` y `next`. Una lista doblemente enlazada circular permite acceder al último nodo desde la cima y rotar cambiando el puntero de cabeza, sin desplazar todos los valores. Los pushes transfieren nodos existentes sin reservar memoria adicional. Pasamos `t_stack **` cuando necesitamos modificar el puntero original. Las estadísticas viajan mediante `t_bench *`, sin variables globales. La estructura `t_msd` agrupa los dos stacks y las estadísticas para la recursión.

**EN.** Each `t_stack` node stores `value`, `index`, `prev` and `next`. A circular doubly linked list gives direct access to the last node and allows rotations by changing the head pointer, without shifting all values. Pushes transfer existing nodes without allocating extra memory. We pass `t_stack **` when we need to modify the original head pointer. Statistics are passed through `t_bench *`, without global variables. The `t_msd` context groups both stacks and statistics for recursion.

| Instruction | ES | EN |
|---|---|---|
| `sa`, `sb`, `ss` | Intercambiar los dos primeros nodos de A, B o ambos | Swap the first two nodes of A, B or both |
| `pa`, `pb` | Trasladar la cima B→A o A→B | Move the top B→A or A→B |
| `ra`, `rb`, `rr` | Cima al final de A, B o ambos | Move top to bottom in A, B or both |
| `rra`, `rrb`, `rrr` | Último a la cima de A, B o ambos | Move bottom to top in A, B or both |

**Pregunta / Question:** Why use a circular doubly linked list instead of an array?  
**ES:** Rotaciones O(1) en CPU y acceso directo a ambos extremos; a cambio, las búsquedas requieren recorrer nodos y cada nodo almacena dos punteros.  
**EN:** O(1) CPU-time rotations and direct access to both ends; the trade-off is sequential searches and two pointers per node.

## 3. Modelo de complejidad / Complexity model

**ES.** El subject mide la complejidad por las instrucciones Push_swap generadas. Buscar posiciones, calcular índices y comparar valores no añade instrucciones. Big O es una cota superior de crecimiento, no un número exacto ni una garantía de alcanzar 700 o 5500 operaciones. Las operaciones combinadas cuentan una sola vez. La memoria de los nodos es O(n); el espacio auxiliar excluye esos nodos y la salida transmitida.

**EN.** The subject measures complexity in generated Push_swap instructions. Searching positions, ranking values and comparing integers do not add instructions. Big O is an upper bound on growth, not an exact count or a guarantee of reaching 700 or 5500 operations. Combined instructions count once. Node storage is O(n); auxiliary space excludes these nodes and streamed output.

| Strategy | Operation bound / Cota | Auxiliary space / Espacio auxiliar |
|---|---|---|
| SIMPLE | O(n²) | O(1) |
| MEDIUM | O(n√n) target; formal caveat below / objetivo; ver reserva | O(1) |
| COMPLEX | O(n log n) | O(log n) |
| ADAPTIVE | Depends on regime / depende del régimen | O(log n) worst case / peor caso |

CPU time is different: pairwise disorder and ranking take O(n²) CPU time; greedy candidate evaluation may be more expensive still. / El tiempo de CPU es distinto: desorden y ranking por pares cuestan O(n²); la evaluación de candidatos greedy puede ser todavía más costosa.

## 4. SIMPLE — Greedy Insertion Sort

**ES.** Para más de cinco números, enviamos dos a B, dejamos tres en A seleccionando siempre el candidato con menor coste de traslado, ordenamos esos tres, reinsertamos B en A seleccionando de nuevo el candidato más barato y finalmente rotamos A hasta situar el mínimo en la cima. B se mantiene circularmente descendente durante la ida; A, circularmente ascendente durante la vuelta. La posición de inserción se obtiene buscando el sucesor adecuado en A o el predecesor en B; si no existe se usa el mínimo o máximo respectivamente.

**EN.** For more than five numbers, we push two to B, leave three in A by repeatedly selecting the cheapest candidate, sort those three, reinsert B into A using the cheapest candidate again, and finally rotate A until its minimum is on top. B stays circularly descending during the outward phase; A stays circularly ascending during reinsertion. The insertion target is the appropriate successor in A or predecessor in B; if none exists, we use the minimum or maximum respectively.

### Rotation cost / Coste de rotaciones

`find_best_candidate` → `find_insert_position` → `get_best_rotation` → `execute_rotations`.

For positions pA, pB and sizes a, b, compare four direction combinations / Se comparan cuatro combinaciones de dirección:

- Forward / directa: `pA`, `pB`.
- Reverse / inversa: `pA-a`, `pB-b` (zero if already on top / cero si ya está arriba).
- Same direction / misma dirección: cost = max(|rA|, |rB|), using `rr` or `rrr`.
- Opposite directions / direcciones opuestas: cost = |rA| + |rB|.

Example / Ejemplo: A needs 4 forward rotations and B needs 3. Independently that is 7; with `rr rr rr ra`, it is 4. Then one push. / Por separado serían 7; combinándolas son 4. Después un push.

### Proof / Demostración

**ES.** En un stack de tamaño m, cualquier posición se alcanza en como máximo floor(m/2) rotaciones por el camino corto. Los tamaños de A y B suman n, así que posicionar ambos requiere como máximo n/2 rotaciones usando esa combinación; el algoritmo elige una combinación igual o mejor. Cada traslado añade un push. Hay n−5 traslados en la primera fase (tras los dos iniciales), n−3 en la vuelta, un coste constante para ordenar tres y O(n) para la rotación final. Por tanto, O(n) traslados de coste O(n) dan O(n²). No reservamos nuevas estructuras proporcionales a n.

**EN.** In a stack of size m, any position can be reached in at most floor(m/2) rotations along the shorter path. A and B have n elements in total, so positioning both costs at most n/2 rotations using that combination; the algorithm chooses an equal or better combination. Each transfer adds one push. There are n−5 outward transfers after the initial two, n−3 return transfers, constant work to sort three and O(n) final rotations. Hence O(n) transfers at O(n) cost yield O(n²). No additional structures proportional to n are allocated.

**Pregunta / Question:** Why is SIMPLE faster in our tests?  
**ES:** Greedy y las rotaciones combinadas reducen mucho las constantes; una cota cuadrática no implica que sea peor para tamaños concretos.  
**EN:** Greedy selection and combined rotations reduce constants significantly; a quadratic upper bound does not imply worse performance at specific sizes.

## 5. MEDIUM — Rank-based Chunk Sort

**ES.** Asignamos índices consecutivos de 0 a n−1. Dividimos en rangos de tamaño k = 3 × ceil(sqrt(n)). Buscamos el miembro del chunk actual más cercano a la cima de A mediante `find_closest`, lo rotamos arriba y ejecutamos `pb`. Si pertenece a la mitad inferior, rotamos B; podemos combinar esa rotación con una pendiente de A mediante `rr`. Agotado un rango, avanzamos sus límites. Finalmente extraemos el máximo de B repetidamente con `pa`.

**EN.** We assign consecutive ranks from 0 to n−1. We divide them into ranges of size k = 3 × ceil(sqrt(n)). `find_closest` finds the nearest member of the active chunk in A; we rotate it to the top and execute `pb`. For ranks in the lower half, we rotate B, possibly combining it with a pending A rotation through `rr`. Once a range is exhausted, we advance the boundaries. Finally, we repeatedly extract the maximum from B using `pa`.

| n | Chunk width / Tamaño | Chunks |
|---:|---:|---:|
| 100 | 30 | 4 |
| 500 | 69 | 8 |

### Complexity argument / Argumento de complejidad

**ES.** Hay O(√n) chunks de O(√n) elementos. La idea es gastar O(n) rotaciones acumuladas por chunk durante la ida y O(k) por extracción durante la vuelta. Los pushes aportan 2n operaciones y las rotaciones adicionales de B durante la ida como máximo n. Así, si se justifican ambas cotas de rotación, el resultado es O(n√n). La agrupación circular ayuda a la reconstrucción: los chunks nuevos se insertan alrededor del punto de corte de B, con sus mitades en extremos opuestos. Pero no basta con decir que hay √n chunks: debe demostrarse que las búsquedas bidireccionales y los cambios de cabeza mantienen las cotas acumuladas. No presentamos esa prueba como cerrada; O(n²) es una cota conservadora demostrable contando n traslados de O(n) en cada fase. No confundir resultados experimentales con una prueba de peor caso.

**EN.** There are O(√n) chunks of O(√n) elements. The intended budget is O(n) accumulated rotations per chunk during partitioning and O(k) per extraction during reconstruction. Pushes contribute 2n operations and the extra B rotations during partitioning contribute at most n. If both rotation bounds are established, the result is O(n√n). Circular grouping helps reconstruction: new chunks are inserted around B's cut, with their halves at opposite ends. However, simply having √n chunks is not sufficient: the bidirectional searches and changes of head must preserve the accumulated bounds. We do not present that proof as complete; O(n²) is a conservative provable bound from n O(n)-cost transfers in each phase. Experimental results are not a worst-case proof.

**Pregunta / Question:** Why multiply the chunk width by three?  
**ES:** Es un ajuste empírico que reduce el número de rangos y cambia el coste de reconstrucción; no cambia el orden asintótico del tamaño del chunk.  
**EN:** It is empirical tuning that reduces the number of ranges and changes reconstruction cost; it does not change the asymptotic order of the chunk width.

## 6. COMPLEX — Recursive MSD Radix Sort

**ES.** Asignamos índices 0…n−1 y empezamos por el bit más significativo. `msd_sort_a` separa los ceros hacia B y mantiene los unos en A; `msd_sort_b` separa los unos hacia A y mantiene los ceros en B. Cada llamada conoce el tamaño del segmento. Primero procesamos los rangos altos y después los bajos, que se colocan encima. Restauramos las rotaciones si hay elementos ajenos al segmento. Las particiones terminan cuando ya se han trasladado todos los elementos necesarios. En segmentos de uno o dos elementos usamos casos base.

**EN.** We assign ranks 0…n−1 and start at the most significant bit. `msd_sort_a` pushes zero-bit ranks to B and keeps one-bit ranks in A; `msd_sort_b` pushes one-bit ranks to A and keeps zero-bit ranks in B. Each call knows its segment size. We process higher ranges first, then lower ranges, which are placed on top. Rotations are restored when elements outside the segment must be protected. Partitioning stops when all required transfers are complete. One- or two-element segments use direct base cases.

```text
16 ranks, bit 3
          [0..15]
         /       \
     [0..7]    [8..15]       bit 2
     /   \      /    \
   0..3 4..7  8..11 12..15   bit 1
    ...                       size <= 2: base cases
```

### Proof / Demostración

**ES.** Para un segmento de m elementos, `partition_a/b` recorre como máximo m elementos con pushes o rotaciones, y restaura como máximo m rotaciones. Coste ≤ 2m. En cada nivel los segmentos son disjuntos y suman como máximo n elementos: coste ≤ 2n. Los índices necesitan ceil(log2(n)) bits; cada llamada baja un bit. Por tanto, O(n) por nivel × O(log n) niveles = O(n log n). Los casos base añaden O(n). La pila de llamadas usa O(log n) espacio auxiliar. `assign_index` tiene coste CPU O(n²), pero no emite instrucciones.

**EN.** For a segment of m elements, `partition_a/b` examines at most m elements through pushes or rotations and restores at most m rotations. Cost ≤ 2m. At each level, disjoint segments contain at most n elements: cost ≤ 2n. Ranks require ceil(log2(n)) bits; each call decreases the bit. Therefore O(n) per level × O(log n) levels = O(n log n). Base cases add O(n). The call stack uses O(log n) auxiliary space. `assign_index` takes O(n²) CPU time but emits no instructions.

**Pregunta / Question:** Why restore rotations?  
**ES:** Para que los elementos de otros segmentos permanezcan fuera del segmento activo y se preserve el orden relativo necesario.  
**EN:** To keep elements from other segments outside the active segment and preserve the required relative order.

**Pregunta / Question:** How do you know the zero/one counts?  
**ES:** Los segmentos representan rangos consecutivos alineados por prefijo binario; hay hasta 2^bit índices con cero en esa posición. En nuestro código `zeros = min(size, 1 << bit)` y `ones = size - zeros`.  
**EN:** Segments represent consecutive ranges aligned by binary prefix; up to 2^bit ranks have a zero at that position. Our code uses `zeros = min(size, 1 << bit)` and `ones = size - zeros`.

## 7. ADAPTIVE and disorder / ADAPTIVE y desorden

**ES.** Antes de emitir operaciones contamos pares invertidos: un elemento mayor que otro situado después. Hay n(n−1)/2 pares. Dividimos inversiones entre pares totales. Para n<2 devolvemos 0. No seleccionamos el algoritmo por tamaño ni por la media de nuestras pruebas: los umbrales vienen del subject.

**EN.** Before emitting operations, we count inverted pairs: a larger element appearing before a smaller one. There are n(n−1)/2 pairs. We divide inversions by total pairs. For n<2 we return 0. We do not select by input size or benchmark averages: the thresholds come from the subject.

| Disorder | Strategy | Example / Ejemplo |
|---:|---|---|
| 0% | NONE | 1 2 3 4 5 |
| 10% | SIMPLE | 2 1 3 4 5 |
| 20% | MEDIUM | 3 1 2 4 5 |
| 30% | MEDIUM | 3 2 1 4 5 |
| 50% | COMPLEX | 4 2 3 1 5 |
| 60% | COMPLEX | 4 3 2 1 5 |
| 100% | COMPLEX | 5 4 3 2 1 |

**ES.** Ejemplo: `[3,1,2,4,5]` tiene dos inversiones (3,1 y 3,2) de diez pares, es decir, 20%. Selecciona MEDIUM. El peor caso global de ADAPTIVE queda acotado por O(n²), aunque cada régimen tiene su objetivo propio.  
**EN.** Example: `[3,1,2,4,5]` has two inversions (3,1 and 3,2) out of ten pairs, i.e. 20%. It selects MEDIUM. ADAPTIVE has an overall O(n²) upper bound, although each regime has its own target.

## 8. Parsing, errors and memory / Parsing, errores y memoria

**ES.** `parse_options` reconoce los selectores y `--bench` antes de los números; por defecto ADAPTIVE. `parse_numbers` acepta argumentos separados y cadenas de enteros, comprueba signos, dígitos, rango de int y duplicados. Los errores escriben `Error\n` en STDERR y finalizan; sin argumentos, salida silenciosa. Las rutas de error deben liberar lo reservado antes de llamar a `handle_error`.

**EN.** `parse_options` recognizes selectors and `--bench` before integer arguments; ADAPTIVE is the default. `parse_numbers` accepts separate arguments and strings of integers, checks signs, digits, int range and duplicates. Errors write `Error\n` to STDERR and exit; no arguments produce no output. Error paths must free allocated memory before calling `handle_error`.

**Pregunta / Question:** Why use a long when parsing an int?  
**ES:** Para comprobar los límites antes de convertir a int; hay que verificar durante la acumulación para evitar desbordar también el tipo temporal.  
**EN:** To check bounds before converting to int; checks must occur during accumulation to avoid overflowing the temporary type as well.

## 9. Benchmark and results / Benchmark y resultados

**ES.** Las operaciones se escriben exclusivamente en STDOUT, el benchmark en STDERR. `t_bench` guarda el desorden, la estrategia ejecutada, el total y los once contadores. `stats == NULL` permite al checker ejecutar operaciones sin imprimirlas. `stats->enabled` controla el registro de contadores. Una operación combinada incrementa un único contador y el total una sola vez.

**EN.** Instructions are written only to STDOUT, benchmark metrics to STDERR. `t_bench` stores disorder, executed strategy, total and eleven counters. `stats == NULL` allows the checker to execute instructions silently. `stats->enabled` controls counter collection. A combined instruction increments one counter and the total once.

### Latest local campaign / Última campaña local

100 random inputs per size, same inputs for each strategy, 400 runs per size. / 100 entradas aleatorias por tamaño, iguales para las cuatro estrategias, 400 ejecuciones por tamaño.

| n | Strategy | Min | Max | Mean / Media | Excellent / Excelente | Checker OK |
|---:|---|---:|---:|---:|---:|---:|
| 100 | SIMPLE | 495 | 632 | 560.72 | 100/100 | 100/100 |
| 100 | MEDIUM | 575 | 736 | 648.22 | 96/100 | 100/100 |
| 100 | COMPLEX | 725 | 785 | 759.01 | 0/100 | 100/100 |
| 100 | ADAPTIVE | 580 | 785 | 708.56 | 43/100 | 100/100 |
| 500 | SIMPLE | 4775 | 5344 | 5078.24 | 100/100 | 100/100 |
| 500 | MEDIUM | 5462 | 6283 | 5872.50 | 2/100 | 100/100 |
| 500 | COMPLEX | 5197 | 5344 | 5276.81 | 100/100 | 100/100 |
| 500 | ADAPTIVE | 5197 | 6283 | 5510.51 | 59/100 | 100/100 |

| Input | Pass / Mínimo | Good / Bueno | Excellent / Excelente |
|---:|---:|---:|---:|
| 100 | <2000 | <1500 | <700 |
| 500 | <12000 | <8000 | <5500 |

**ES.** Además, 24 pruebas exhaustivas de tres elementos y 480 de cinco: todas OK. Total de ambas campañas: 1304 pruebas correctas con el checker propio. Falta repetir con el checker oficial para independencia. SIMPLE lidera las muestras; COMPLEX es estable con 500; MEDIUM limita el rendimiento de ADAPTIVE con 500. No garantizamos excelencia en cualquier entrada ni la nota máxima. La hoja indica que generalmente COMPLEX debería superar a SIMPLE; nuestra optimización greedy explica por qué no sucede en estas muestras, y debemos demostrarlo también con los 50 números solicitados.

**EN.** In addition, 24 exhaustive tests of three elements and 480 of five: all OK. Total across both campaigns: 1304 successful tests using our own checker. Repeat with the reference checker for independent validation. SIMPLE leads the samples; COMPLEX is stable at 500; MEDIUM limits ADAPTIVE performance at 500. We do not guarantee excellent counts for every input or a perfect grade. The scale notes that COMPLEX should generally outperform SIMPLE; greedy optimization explains why this does not happen in our samples, and we should demonstrate it on the requested 50-number test as well.

## 10. Bonus checker / Checker bonus

**ES.** Lee instrucciones completas por STDIN mediante `get_next_line(0)`, valida exactamente el nombre y salto de línea, ejecuta sin imprimir usando `stats == NULL`. Al EOF, imprime OK si A está ordenado y B vacío, KO en otro caso. Una instrucción inválida produce Error en STDERR. `execute_line` devuelve 0 si no reconoce la instrucción y 1 si la ejecuta. El llamador libera la línea, ambos stacks y el stash de GNL antes de terminar. `free_stacks(t_stack **a, t_stack **b)` permite liberar y poner a NULL las cabezas originales.

**EN.** It reads complete instructions from STDIN using `get_next_line(0)`, validates the exact name and newline, and executes silently using `stats == NULL`. At EOF it prints OK if A is sorted and B is empty, otherwise KO. Invalid instructions produce Error on STDERR. `execute_line` returns 0 for an unknown instruction and 1 when executed. The caller frees the line, both stacks and GNL's stash before exiting. `free_stacks(t_stack **a, t_stack **b)` frees and nulls the original heads.

### The GNL issue / El problema de GNL

```text
input: sa\npb\nxx\npa\nra\n
line at error: xx\n
stash:         pa\nra\n\0  (7 bytes)
```

**ES.** `read` puede leer más de una línea. Al abortar antes de EOF, GNL conservaba siete bytes todavía alcanzables desde su variable estática. `free(line)` no libera otra reserva. Añadimos una petición de limpieza `get_next_line(-1)` que libera el stash y lo pone a NULL, solo invocada por el checker en su ruta de error. No modificamos `handle_error`, compartida con push_swap. Valgrind pasó de 13 reservas/12 liberaciones a 13/13, cero bytes pendientes y cero errores en ese caso.

**EN.** `read` may read more than one line. Aborting before EOF left seven bytes still reachable through GNL's static pointer. `free(line)` cannot free a separate allocation. We added a cleanup request `get_next_line(-1)` that frees and nulls the stash, called by the checker on its error path. We did not change `handle_error`, which is shared with push_swap. Valgrind went from 13 allocations/12 frees to 13/13, zero outstanding bytes and zero errors in that case.

## 11. Live coding — `--count-only` (10 minutes / minutos)

**ES.** La hoja de evaluación pide añadir durante la defensa un flag que muestre solamente el total de instrucciones. No está implementado como parte de esta guía. Practicad en una copia de trabajo aparte. El ejemplo de la hoja muestra 3 para `3 2 1`, pero el resultado correcto depende de vuestro algoritmo: debe coincidir con el número de instrucciones que vuestra versión emitiría sin el flag.

**EN.** The evaluation scale asks you to add a flag during the defense that prints only the total number of instructions. This guide does not implement it in the project. Practice in a separate working copy. The scale's example shows 3 for `3 2 1`, but the correct result depends on your algorithm: it must match the instruction count your version would emit without the flag.

### Minimal plan / Plan mínimo

| Time | ES | EN |
|---|---|---|
| 0–2 min | Añadir `count_only` a `t_bench` en `includes/push_swap.h`; `ft_bzero` ya lo inicializa a 0. | Add `count_only` to `t_bench` in the header; `ft_bzero` already initializes it to 0. |
| 2–3 min | Reconocer `--count-only` en `handle_selected` de `parse_options.c`. | Recognize `--count-only` in `handle_selected` in `parse_options.c`. |
| 3–6 min | En los once wrappers de `srcs/operations/`, contar si `stats && (stats->enabled || stats->count_only)` y emitir solo si `stats && !stats->count_only`. | In all eleven wrappers, count if `stats && (stats->enabled || stats->count_only)` and print only if `stats && !stats->count_only`. |
| 6–7 min | En `main`, imprimir `opt.bench.total_operations` y salto a fd 1 cuando `count_only`; mantener benchmark en fd 2 si también se pide. | In `main`, print `opt.bench.total_operations` and newline to fd 1 when `count_only`; preserve benchmark on fd 2 if also requested. |
| 7–10 min | Compilar, revisar Norminette, demostrar casos ordenado, inverso, aleatorio y error. | Build, check Norminette, demonstrate sorted, reversed, random and invalid inputs. |

Do not pass NULL to silence push_swap: it would disable counters too. / No pasar NULL para silenciar push_swap: desactivaría también los contadores.

If adding lines exceeds Norminette, extract a small helper; do not introduce globals. / Si se excede Norminette, extraer un helper pequeño; no introducir globales.

```fish
# After implementing / Después de implementar
make
norminette
./push_swap 3 2 1 | wc -l
./push_swap --count-only 3 2 1
./push_swap --count-only 1 2 3
set ARG (shuf -i 1-500 -n 100)
./push_swap --complex $ARG | wc -l
./push_swap --count-only --complex $ARG
./push_swap --count-only --bench --complex $ARG
./push_swap --count-only 1 1
```

Expected / Esperado: matching counts, sorted input prints `0`, invalid input prints only Error on stderr; combined bench stays on stderr. Do not pipe count-only output into a checker because it is not an instruction stream. / Totales iguales, entrada ordenada imprime `0`, entrada inválida solo Error por stderr; benchmark combinado sigue en stderr. No enviar count-only al checker porque no es una lista de instrucciones.

## 12. Evaluation rehearsal / Ensayo de evaluación

Commands use Fish in Linux/WSL. Use the supplied official checker executable (`checker_linux` here; adapt its filename to your environment). / Comandos para Fish en Linux/WSL. Usar el checker oficial facilitado (`checker_linux` aquí; adaptar nombre).

### A. Mandatory preliminaries / Preliminares

- [ ] Both learners present; submitted repository and contributions documented. / Ambos presentes; repositorio entregado y contribuciones documentadas.
- [ ] README exact required italic opening, Description, Instructions, Resources including AI use, algorithms and contributions. / Primera línea exacta en cursiva, secciones y contribuciones.
- [ ] Check the actual submission, not just the collaboration repository. / Comprobar la entrega real, no solo el repositorio de colaboración.

**Important / Importante:** the scale specifies `This activity has been created as part of the 42 curriculum by <login1>, <login2>`; check the exact full wording against your subject and scale. The older README opened with “This project was created…” and used “Usage” instead of “Instructions”; verify the final version fixes both. / La versión antigua tenía otra frase y “Usage”; comprobad que la final lo corrige.

```fish
norminette
make fclean
make
make
make clean
make
make re
make bonus
make bonus
```

Expected / Esperado: builds succeed, `-Wall -Wextra -Werror`, second unchanged make does not relink. Verify binary timestamps if in doubt. / Compila; no relink sin cambios; verificar marcas de tiempo si hay dudas.

### B. Errors, selectors and identity / Errores, selectores e identidad

```fish
./push_swap 1 hello 2
./push_swap 1 2 1
./push_swap 2147483648
./push_swap -2147483649
./push_swap --simple --complex 3 2 1
./push_swap --unknown 3 2 1
./push_swap --simple
./push_swap
./push_swap 42
./push_swap 2 3
./push_swap 0 1 2 3
./push_swap 0 1 2 3 4 5 6 7 8 9
for strategy in simple medium complex adaptive
    ./push_swap --$strategy 5 4 3 2 1 | ./checker_linux 5 4 3 2 1
end
```

First seven commands: Error; remaining identity commands: no output; pipelines: OK. / Primeros siete: Error; identidad: sin salida; pipelines: OK.

### C. Small and large inputs / Entradas pequeñas y grandes

```fish
./push_swap 2 1 0 | ./checker_linux 2 1 0
./push_swap 2 1 0 | wc -l
./push_swap 5 1 4 2 3 | ./checker_linux 5 1 4 2 3
./push_swap 5 1 4 2 3 | wc -l
for n in 50 100 500
    set ARG (shuf -i 1-1000 -n $n)
    for strategy in simple medium complex adaptive
        echo "=== $n / $strategy ==="
        ./push_swap --$strategy --bench $ARG | ./checker_linux $ARG
    end
end
```

Scale / Hoja: 3 numbers ≤5 acceptable, ≤3 good; 5 numbers ≤15 acceptable, ≤12 good. Repeat 100 numbers 2–3 times, 500 twice. / Repetir 100 números 2–3 veces y 500 dos veces. All must sort correctly; compare counts with section 9.

### D. Benchmark and Valgrind / Benchmark y Valgrind

```fish
set ARG (shuf -i 1-500 -n 100)
./push_swap --simple --bench $ARG > /tmp/ps.ops 2> /tmp/ps.bench
wc -l /tmp/ps.ops
sort /tmp/ps.ops | uniq -c
cat /tmp/ps.bench
./checker_linux $ARG < /tmp/ps.ops
./push_swap --simple $ARG > /tmp/ps.plain 2> /tmp/ps.err
cmp /tmp/ps.ops /tmp/ps.plain
wc -c /tmp/ps.err
for strategy in simple medium complex adaptive
    valgrind --leak-check=full --show-leak-kinds=all ./push_swap --$strategy $ARG > /dev/null
end
valgrind --leak-check=full --show-leak-kinds=all ./push_swap 1 2 1
```

Expected / Esperado: total and counters match; `cmp` silent; plain stderr 0 bytes; no memory errors or outstanding allocations. Invalid input intentionally exits with Error.

### E. Bonus tests from scale / Pruebas bonus de la hoja

```fish
make bonus
./checker 1 hello 2
./checker 1 2 1
./checker 2147483648
./checker
printf 'xx\n' | ./checker 1 2
printf ' sa\n' | ./checker 1 2
printf 'sa \n' | ./checker 1 2
printf 'sa\npb\nrrr\n' | ./checker 0 9 1 8 2 7 3 6 4 5
./checker 0 1 2 < /dev/null
printf 'pb\nra\npb\nra\nsa\nra\npa\npa\n' | ./checker 0 9 1 8 2
printf 'sa\npb\nxx\npa\nra\n' | valgrind --leak-check=full --show-leak-kinds=all ./checker 3 2 1
```

Expected / Esperado: Error for invalid arguments/instructions; no output with no arguments; KO for the first valid sequence; OK for sorted input and the final valid sorting sequence; last invalid sequence Error and zero outstanding bytes. Repeat with other permutations. Bonus is evaluated only if mandatory is excellent according to the scale; eligibility is not yet guaranteed. / Bonus solo si la parte obligatoria es excelente según la hoja; elegibilidad no garantizada.

## 13. Rapid-fire questions / Preguntas rápidas

| Question / Pregunta | ES | EN |
|---|---|---|
| Is the solution minimal? | No necesariamente; optimizamos el número de instrucciones. | Not necessarily; we optimize the instruction count. |
| Why normalize values? | Los índices conservan el orden y permiten operar con rangos y bits sin depender del signo original. | Ranks preserve order and allow ranges and bits independent of original signs. |
| Why `rr` counts once? | Es una única instrucción válida que rota ambos stacks. | It is one valid instruction rotating both stacks. |
| What happens on an empty stack? | La operación imposible no altera ese stack. | An impossible operation leaves that stack unchanged. |
| Why stderr for benchmark? | Para que el checker reciba exclusivamente instrucciones. | So the checker receives only instructions. |
| Why not always SIMPLE? | El subject exige tres clases y selección por desorden; los datos finitos no determinan la cota asintótica. | The subject requires three classes and disorder-based selection; finite samples do not determine asymptotic bounds. |
| Why check B is empty? | A ordenado no basta si faltan elementos. | Sorted A is insufficient if elements are missing. |
| How did you use AI? | Como apoyo para aprendizaje, revisión, razonamiento, pruebas y documentación; ambos revisamos y entendemos las decisiones. | As an aid for learning, review, reasoning, testing and documentation; both of us review and understand the decisions. |

## 14. Remaining checks / Comprobaciones pendientes

- [ ] Re-run final build and Norminette after the last changes; verify `clean` and `re` explicitly. / Repetir tras los últimos cambios; comprobar `clean` y `re` explícitamente.
- [ ] Use the official checker for the final 50/100/500 tests and small-input operation counts. / Usar checker oficial y verificar límites de entradas pequeñas.
- [ ] Verify all exact bonus scale tests, including malformed whitespace. / Comprobar los casos exactos de bonus, incluidos espacios.
- [ ] Complete the MEDIUM worst-case proof or revise its implementation if required. / Completar la demostración de MEDIUM o revisar implementación si procede.
- [ ] Verify final README exact wording and sections against scale. / Verificar formato exacto del README.
- [ ] Practice the ten-minute live coding task independently, then revert practice-only changes. / Ensayar individualmente el ejercicio de diez minutos y revertir cambios de práctica.

## Sources / Fuentes

- 42 Intra, *Scale for project PUSH_SWAP*, supplied PDF `Intra Projects push_swap Edit(4).pdf`, pp. 1–7: preliminaries (2), errors/flags/identity (3), small/100/benchmark/algorithm questions (4), 50/500/live coding (5), bonus cases (5–6).
- 42, *Push_swap* English subject, supplied PDF `en.subject-push_swap(ingles)(4).pdf`, section VI.1–VI.3.3, PDF pp. 10–13: group, operations, operation-count complexity and disorder regimes.
- Collaboration repository: https://github.com/FelixRodriguezG/push_swap_rank1_bcn42 — `srcs/strategies/{simple,medium,complex}.c`, `srcs/utils/{simple_utils,medium_utils,complex_utils}.c`, `srcs/parsing/parse_options.c`, `srcs/main.c`, `srcs/operations/rotate_movements.c`, `srcs/bench/bench.c`, and the README.
- Local test outputs supplied during preparation on 7 December 2026; no independent execution or official grade is claimed by this guide.
