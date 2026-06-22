# AUDITORIA TECNICA DE RUBRICA - UPlayTF

## 1. Resumen general del proyecto
UPlayTF es una aplicacion musical visual desarrollada en C++/CLI Windows Forms, inspirada en el flujo de apps tipo Spotify pero con identidad propia. El proyecto integra catalogo musical, busqueda rapida, favoritos, playlists, biblioteca del usuario, ranking, recomendaciones, persistencia con archivos de texto y reproduccion simulada con barra inferior y `Timer`.

La aplicacion trabaja sobre un dataset base grande cargado desde codigo y conserva el estado modificable del usuario mediante archivos `.txt`. A nivel tecnico, el proyecto integra estructuras de datos propias, algoritmos de ordenamiento, lambdas, recursividad y modulos conectados entre si.

## 2. Estructuras de datos propias implementadas
| Estructura | Archivo donde esta implementada | Donde se usa en la app | Para que sirve | Evidencia concreta |
|---|---|---|---|---|
| `ListaSimple<T>` | `UPlayTF/Estructuras/ListaSimple.h` | Catalogo base, favoritos, resultados de busqueda, ranking, recomendaciones, vertices/aristas auxiliares | Lista enlazada simple generica base del proyecto | Metodos `agregarFinal`, `obtenerPorPosicion`, `filtrar`, `paraCada` |
| `ListaDoble<T>` | `UPlayTF/Estructuras/ListaDoble.h` | Playlists | Mantener canciones de cada playlist con insercion y eliminacion propia | `Playlist` usa `ListaDoble<Cancion> canciones` en `UPlayTF/Entidades/Playlist.h` |
| `Pila<T>` | `UPlayTF/Estructuras/Pila.h` | Tu Biblioteca / historial | Guardar historial de reproducciones tipo LIFO | `GestorMusical::registrarReproduccion`, `obtenerHistorial`, `obtenerUltimasReproducciones` |
| `Cola<T>` | `UPlayTF/Estructuras/Cola.h` | Cola de reproduccion, autoplay, cola sugerida | Gestionar reproduccion pendiente tipo FIFO | `GestorMusical::agregarAColaPorCodigo`, `reproducirSiguienteEnCola` |
| `Heap<T>` | `UPlayTF/Estructuras/Heap.h` | Ranking | Priorizar canciones por reproducciones usando MaxHeap | `rankingReproducciones`, `reconstruirRanking`, `obtenerTopCanciones`, `heapSort` |
| `HashTable<T>` | `UPlayTF/Estructuras/HashTable.h` | Buscar | Busqueda rapida por titulo, artista, album, genero y palabras individuales | `indiceBusquedaRapida`, `indexarCancionEnHash`, `buscarCancionesHash` |
| `Grafo<T>` | `UPlayTF/Estructuras/Grafo.h` | Recomendaciones | Modelar similitud musical entre canciones | `grafoRecomendaciones`, `construirGrafoRecomendaciones`, `bfs`, `dfs` |
| `ArbolBinario<T>` | `UPlayTF/Estructuras/ArbolBinario.h` | Catalogo | Ordenar canciones por reproducciones mediante recorrido ordenado | `arbolPorReproducciones`, `obtenerCancionesOrdenadasPorReproduccionesArbol` |
| `AVL<T>` | `UPlayTF/Estructuras/AVL.h` | Catalogo | Indices balanceados por titulo y por artista | `avlPorTitulo`, `avlPorArtista`, `buscarPorClave`, `recorridoInOrden` |

### Evidencia de uso por pantalla o funcionalidad
- `Catalogo`: `AVL<T>` y `ArbolBinario<T>` desde `MainForm::obtenerCancionesCatalogoSegunOrdenActual`.
- `Buscar`: `HashTable<T>` desde `MainForm::cargarBusquedaEnTabla` -> `GestorMusical::buscarCancionesHash`.
- `Favoritos`: `ListaSimple<T>` y estado centralizado en `GestorMusical`.
- `Playlists`: `ListaDoble<T>` y ordenamientos propios en `GestorMusical::obtenerCancionesPlaylistOrdenadas`.
- `Tu Biblioteca`: `Pila<T>` para historial y `Cola<T>` para cola.
- `Ranking`: `Heap<T>` desde `GestorMusical::reconstruirRanking` y `obtenerTopCanciones`.
- `Recomendaciones`: `Grafo<T>` + `ListaSimple<T>` + `Cola<T>` para reproduccion sugerida.

## 3. Ordenamientos implementados
| Algoritmo o enfoque | Archivo donde esta implementado | Donde se usa | Criterio de ordenamiento | Uso real dentro del sistema | Complejidad esperada |
|---|---|---|---|---|---|
| QuickSort propio | `UPlayTF/Estructuras/Ordenamientos.h` | Playlists | Artista, luego titulo y codigo | `GestorMusical::obtenerCancionesPlaylistOrdenadas("artista")` | Promedio `O(n log n)`, peor `O(n^2)` |
| MergeSort propio | `UPlayTF/Estructuras/Ordenamientos.h` | Playlists y Recomendaciones | Playlist por titulo; recomendaciones por puntaje | `GestorMusical::obtenerCancionesPlaylistOrdenadas("titulo")`, `ordenarYLimitarRecomendaciones` | `O(n log n)` |
| ShellSort propio | `UPlayTF/Estructuras/Ordenamientos.h` | Playlists | Duracion, luego titulo | `GestorMusical::obtenerCancionesPlaylistOrdenadas("duracion")` | Depende de gaps; usualmente mejor que insercion simple |
| HeapSort / extraccion repetida de maximos | `UPlayTF/Estructuras/Heap.h` | Ranking | Reproducciones descendentes | `Heap::heapSort`, `GestorMusical::obtenerRankingPorReproducciones`, `obtenerTopCanciones` | Construccion `O(n)`, extracciones `O(n log n)` |
| Recorrido ordenado por AVL | `UPlayTF/Estructuras/AVL.h` | Catalogo | Titulo o artista | `recorridoInOrden` sobre `avlPorTitulo` y `avlPorArtista` | Insercion/busqueda `O(log n)`, recorrido `O(n)` |
| Recorrido ordenado por ABB | `UPlayTF/Estructuras/ArbolBinario.h` | Catalogo | Reproducciones con desempate | `recorridoInOrden` + inversion en `obtenerCancionesOrdenadasPorReproduccionesArbol` | Promedio `O(log n)` por insercion, peor `O(n)`; recorrido `O(n)` |

### Diferencia importante
- **Ordenamientos algoritmicos propios**: `QuickSort`, `MergeSort`, `ShellSort`, `HeapSort`.
- **Ordenamientos por estructura**: `AVL` y `ArbolBinario`, donde el orden sale del recorrido de una estructura ya construida.

## 4. Lambdas
Se encontraron **al menos 16 lambdas reales** fuera de `legacy_console`. No todas pesan igual para la rubrica, pero si hay varias relevantes.

| Lambda | Archivo | Para que sirve | Relevancia |
|---|---|---|---|
| `[](unsigned char caracter){...}` | `UPlayTF/Gestores/GestorMusical.cpp` | Minusculas en `normalizarTexto` | Utilitaria |
| `[](unsigned char caracter){...}` | `UPlayTF/Entidades/Cancion.h` | Minusculas en `convertirMinusculas` | Utilitaria |
| Comparador de `arbolPorReproducciones` | `UPlayTF/Gestores/GestorMusical.cpp` | Ordenar por reproducciones, titulo y codigo | Alta |
| Extractor de clave `avlPorTitulo` | `UPlayTF/Gestores/GestorMusical.cpp` | Clave por titulo | Alta |
| Extractor de codigo `avlPorTitulo` | `UPlayTF/Gestores/GestorMusical.cpp` | Evitar perder canciones con clave repetida | Alta |
| Extractor de clave `avlPorArtista` | `UPlayTF/Gestores/GestorMusical.cpp` | Clave por artista | Alta |
| Extractor de codigo `avlPorArtista` | `UPlayTF/Gestores/GestorMusical.cpp` | Soporte de varias canciones por artista | Alta |
| Comparador de `rankingReproducciones` | `UPlayTF/Gestores/GestorMusical.cpp` | MaxHeap por reproducciones | Alta |
| Extractor de codigo `grafoRecomendaciones` | `UPlayTF/Gestores/GestorMusical.cpp` | Identificar vertices del grafo | Alta |
| Comparador de recomendaciones por puntaje | `UPlayTF/Gestores/GestorMusical.cpp` | Priorizar recomendaciones con `MergeSort` | Muy alta |
| Comparador playlist por titulo | `UPlayTF/Gestores/GestorMusical.cpp` | Orden alfabetico con `MergeSort` | Muy alta |
| Comparador playlist por artista | `UPlayTF/Gestores/GestorMusical.cpp` | Orden por artista con `QuickSort` | Muy alta |
| Comparador playlist por duracion | `UPlayTF/Gestores/GestorMusical.cpp` | Orden por duracion con `ShellSort` | Muy alta |
| `[&codigoCancion](Cancion& cancion)` | `UPlayTF/Entidades/Playlist.h` | `quitarCancionPorCodigo` | Media |
| `[&codigoCancion](Cancion& cancion)` | `UPlayTF/Entidades/Playlist.h` | `contieneCancion` | Media |
| `[&cancionActualizada](Cancion& cancion)` | `UPlayTF/Entidades/Playlist.h` | `actualizarCancion` | Media |

### Lambdas clave para la rubrica
- `GestorMusical::obtenerCancionesPlaylistOrdenadas`:
  - por titulo
  - por artista
  - por duracion
- `GestorMusical::ordenarYLimitarRecomendaciones`:
  - priorizacion real por puntaje y reproducciones

## 5. Recursividad
| Funcion recursiva | Archivo | Para que sirve | Evidencia |
|---|---|---|---|
| `ArbolBinario::insertarRecursivo` | `UPlayTF/Estructuras/ArbolBinario.h` | Insertar respetando el comparador | Insercion recursiva en hijos izquierdo/derecho |
| `ArbolBinario::buscarRecursivo` | `UPlayTF/Estructuras/ArbolBinario.h` | Buscar un dato en ABB | Llama recursivamente segun comparador |
| `ArbolBinario::recorridoInOrdenRecursivo` | `UPlayTF/Estructuras/ArbolBinario.h` | Obtener datos ordenados | Recorre izquierdo -> nodo -> derecho |
| `ArbolBinario::recorridoPreOrdenRecursivo` | `UPlayTF/Estructuras/ArbolBinario.h` | Recorrido preorden | Recorre nodo -> izquierdo -> derecho |
| `ArbolBinario::recorridoPostOrdenRecursivo` | `UPlayTF/Estructuras/ArbolBinario.h` | Recorrido postorden | Recorre izquierdo -> derecho -> nodo |
| `ArbolBinario::limpiarRecursivo` | `UPlayTF/Estructuras/ArbolBinario.h` | Liberar memoria del arbol | Limpieza recursiva |
| `ArbolBinario::alturaRecursiva` | `UPlayTF/Estructuras/ArbolBinario.h` | Calcular altura | Usa `max` de alturas hijas |
| `AVL::insertarRecursivo` | `UPlayTF/Estructuras/AVL.h` | Insertar y balancear | Insercion recursiva + rotaciones |
| `AVL::buscarNodoPorClave` | `UPlayTF/Estructuras/AVL.h` | Buscar por clave | Desciende recursivamente |
| `AVL::recorridoInOrdenRecursivo` | `UPlayTF/Estructuras/AVL.h` | Retornar datos ordenados | Recorre subarboles |
| `AVL::limpiarRecursivo` | `UPlayTF/Estructuras/AVL.h` | Liberar memoria del AVL | Limpieza recursiva |
| `Grafo::dfsRecursivo` | `UPlayTF/Estructuras/Grafo.h` | DFS del grafo de recomendaciones | Recurre sobre vecinos no visitados |
| `Ordenamientos::quickSortRecursivo` | `UPlayTF/Estructuras/Ordenamientos.h` | QuickSort propio | Recursividad sobre subarreglos |
| `Ordenamientos::mergeSortRecursivo` | `UPlayTF/Estructuras/Ordenamientos.h` | MergeSort propio | Divide en mitades recursivamente |

## 6. Persistencia con archivos
### Archivos usados
- `data/estado_canciones.txt`
- `data/playlists_usuario.txt`
- `data/historial.txt`

### Que guarda cada archivo
| Archivo | Datos guardados | Metodo de guardado | Metodo de carga |
|---|---|---|---|
| `data/estado_canciones.txt` | `codigo|reproducciones|favorito` | `GestorMusical::guardarEstadoCanciones` | `GestorMusical::cargarEstadoCanciones` |
| `data/playlists_usuario.txt` | Playlists y sus canciones por codigo | `GestorMusical::guardarPlaylists` | `GestorMusical::cargarPlaylists` |
| `data/historial.txt` | Historial serializado desde `Reproduccion` | `GestorMusical::guardarHistorial` | `GestorMusical::cargarHistorial` |

### Flujo de persistencia
- La carpeta `data` se asegura con `GestorMusical::asegurarCarpetaData`.
- La carga principal ocurre en `GestorMusical::cargarDatosIniciales` y luego `cargarDatosDesdeArchivos`.
- El guardado general se dispara con `GestorMusical::guardarDatosEnArchivos`.
- `MainForm` llama guardado al cerrar en `MainForm::MainForm_FormClosing`.

### Si un archivo no existe
- No se detecta manejo de error agresivo.
- Si el archivo no existe, simplemente se sigue con el dataset base y estado inicial.
- Esto se evidencia porque los metodos `cargarEstadoCanciones`, `cargarPlaylists` y `cargarHistorial` retornan si `ifstream` no abre.

### Como se reconstruye el estado del usuario
- Reproducciones y favoritos: se aplican por codigo sobre canciones ya cargadas.
- Playlists: se reconstruyen con lineas `PLAYLIST` y `CANCION`, enlazando por codigo de cancion existente.
- Historial: se rehidrata desde `Reproduccion` y se vuelve a apilar.
- Tras cargar, `GestorMusical::cargarDatosDesdeArchivos` sincroniza playlists y marca indices como desactualizados para recomputo lazy.

## 7. Modulos principales de la aplicacion
| Modulo o pantalla | Archivo principal | Funcionalidad | Estructuras usadas | Algoritmos usados |
|---|---|---|---|---|
| Catalogo | `UPlayTF/MainForm.cpp` + `UPlayTF/Gestores/GestorMusical.cpp` | Mostrar catalogo completo, filtrar, reproducir, favoritos, ordenar | `ListaSimple`, `AVL`, `ArbolBinario` | Recorridos InOrden |
| Buscar | `UPlayTF/MainForm.cpp` + `UPlayTF/Gestores/GestorMusical.cpp` | Busqueda rapida por texto | `HashTable`, `ListaSimple` | Hash propio |
| Favoritos | `UPlayTF/MainForm.cpp` + `UPlayTF/Gestores/GestorMusical.cpp` | Mostrar y alternar favoritos | `ListaSimple` | Actualizacion central por codigo |
| Playlists | `UPlayTF/MainForm.cpp` + `UPlayTF/Gestores/GestorMusical.cpp` | Crear playlists, agregar/quitar canciones, ordenar, reproducir | `ListaDoble`, `ListaSimple`, `Cola` | `MergeSort`, `QuickSort`, `ShellSort` |
| Tu Biblioteca | `UPlayTF/MainForm.cpp` + `UPlayTF/Gestores/GestorMusical.cpp` | Historial y cola | `Pila`, `Cola`, `ListaSimple` | FIFO/LIFO |
| Ranking | `UPlayTF/MainForm.cpp` + `UPlayTF/Gestores/GestorMusical.cpp` | Top por reproducciones | `Heap`, `ListaSimple` | `HeapSort` o extraccion repetida |
| Recomendaciones | `UPlayTF/MainForm.cpp` + `UPlayTF/Gestores/GestorMusical.cpp` | Sugerencias musicales y reproduccion de lista sugerida | `Grafo`, `ListaSimple`, `Cola`, `Pila` | `BFS`, `MergeSort` por puntaje |
| Persistencia | `UPlayTF/Gestores/GestorMusical.cpp` | Guardar/cargar estado del usuario | `ListaSimple`, `ListaDoble`, `Pila` | Lectura/escritura secuencial |
| Reproduccion simulada | `UPlayTF/MainForm.cpp` | Play/Pausa, avance por timer, autoplay | `Cola`, `Pila` | `Timer` + cambio de estado |

## 8. Big O sugerido para el informe
| Funcion | Archivo | Que hace | Estructura / algoritmo | Complejidad estimada | Explicacion |
|---|---|---|---|---|---|
| `HashTable::buscar` | `UPlayTF/Estructuras/HashTable.h` | Busca una clave normalizada | HashTable | Promedio `O(1)`, peor `O(n)` | Depende de colisiones en el bucket |
| `AVL::insertar` | `UPlayTF/Estructuras/AVL.h` | Inserta y balancea | AVL | `O(log n)` | Altura balanceada por rotaciones |
| `AVL::buscarPorClave` | `UPlayTF/Estructuras/AVL.h` | Busca canciones por titulo/artista | AVL | `O(log n)` | Navega por altura balanceada |
| `Heap::extraerMax` | `UPlayTF/Estructuras/Heap.h` | Extrae maximo del ranking | Heap | `O(log n)` | Requiere `heapifyDown` |
| `Grafo::bfs` | `UPlayTF/Estructuras/Grafo.h` | Encuentra relacionados por cercania | Grafo | `O(V + E)` | Recorre vertices y aristas alcanzables |
| `Ordenamientos::mergeSort` | `UPlayTF/Estructuras/Ordenamientos.h` | Ordena playlists o recomendaciones | MergeSort | `O(n log n)` | Divide y mezcla |
| `Ordenamientos::quickSort` | `UPlayTF/Estructuras/Ordenamientos.h` | Ordena playlist por artista | QuickSort | Promedio `O(n log n)`, peor `O(n^2)` | Depende del pivote |
| `Ordenamientos::shellSort` | `UPlayTF/Estructuras/Ordenamientos.h` | Ordena playlist por duracion | ShellSort | Variable, mejor que insercion simple | Depende de la secuencia de gaps |
| `Pila::apilar` | `UPlayTF/Estructuras/Pila.h` | Inserta una reproduccion al historial | Pila | `O(1)` | Inserta en la cima |
| `Cola::encolar` | `UPlayTF/Estructuras/Cola.h` | Agrega cancion a cola | Cola | `O(1)` | Inserta al final con puntero `finalNodo` |
| `GestorMusical::guardarEstadoCanciones` | `UPlayTF/Gestores/GestorMusical.cpp` | Persiste canciones modificables | Archivo + `ListaSimple` | `O(n)` | Recorre todo el catalogo |
| `GestorMusical::cargarPlaylists` | `UPlayTF/Gestores/GestorMusical.cpp` | Rehidrata playlists desde texto | Archivo + busqueda lineal | Aproximadamente `O(p + c*k)` | Recorre lineas y busca canciones por codigo |

## 9. Evidencia de integracion
- `HashTable<T>` alimenta `Buscar` mediante `GestorMusical::buscarCancionesHash`.
- `Heap<T>` alimenta `Ranking` mediante `reconstruirRanking`, `obtenerTopCanciones` y `cargarRankingEnTabla`.
- `Grafo<T>` alimenta `Recomendaciones` mediante `construirGrafoRecomendaciones`, `bfs` y `obtenerRecomendacionesParaTi`.
- `Cola<T>` reproduce listas sugeridas y playlists desde `reproducirListaRecomendacionesActual` y `reproducirSiguienteDesdeCola`.
- `Pila<T>` mantiene historial desde `registrarReproduccion` y `cargarHistorialEnTabla`.
- `ListaDoble<T>` organiza canciones de playlists.
- `AVL<T>` y `ArbolBinario<T>` ordenan `Catalogo`.
- `Ordenamientos` organiza canciones dentro de playlists y prioriza recomendaciones.
- Persistencia reconstruye estado del usuario sin reemplazar el dataset base.

## 10. Posibles puntos debiles o pendientes
### A. Pendientes tecnicos
- No se encontro una vista que use `dfs` del grafo en la interfaz; existe como evidencia de recursividad, pero la app usa principalmente `bfs`.
- La carga/guardado de playlists usa busqueda lineal por codigo; con dataset mayor podria optimizarse mas.
- Persistencia funciona, pero no hay manejo de corrupcion de archivos mas alla de ignorar lineas invalidas.
- Algunas operaciones dependen de copias temporales de `Cancion`; aunque favoritos ya se centralizaron, conviene seguir vigilando sincronizacion en futuras ampliaciones.

### B. Pendientes visuales
- Boton `Crear playlist` puede verse desalineado segun el estado actual comentado en el proyecto.
- Botones superiores/inferiores de `Recomendaciones` pueden sentirse desproporcionados.
- Las cards de `Buscar` parecen mas decorativas que funcionales.
- Algunas columnas de tablas pueden cortarse segun resolucion.
- `SplashForm` podria pulirse visualmente antes de entrega final.

### C. Pendientes de documentacion
- Falta UML si se exige formalmente en la entrega.
- Falta un informe formal de Big O redactado como seccion academica.
- Conviene agregar capturas o mapa de pantallas para la sustentacion.
- Conviene documentar el flujo de persistencia y los archivos `data`.

## 11. Checklist final de rubrica
| Requisito | Estado | Evidencia | Comentario |
|---|---|---|---|
| POO y entidades | Cubierto | `Cancion.h`, `Playlist.h`, `Reproduccion.h`, `PerfilUsuario.h`, `Album.h`, `Artista.h` | Entidades separadas con getters/setters y metodos propios |
| Estructuras propias genericas | Cubierto | `Estructuras/*.h` | Templates propios presentes |
| Listas | Cubierto | `ListaSimple.h`, `ListaDoble.h` | Integradas en multiples modulos |
| Pila | Cubierto | `Pila.h`, `GestorMusical::registrarReproduccion` | Usada en historial |
| Cola | Cubierto | `Cola.h`, `reproducirSiguienteEnCola` | Usada en cola y autoplay |
| Heap | Cubierto | `Heap.h`, `reconstruirRanking` | Ranking funcional |
| HashTable | Cubierto | `HashTable.h`, `buscarCancionesHash` | Buscar funcional |
| Grafo | Cubierto | `Grafo.h`, `construirGrafoRecomendaciones` | Recomendaciones funcionales |
| Arbol binario | Cubierto | `ArbolBinario.h`, `obtenerCancionesOrdenadasPorReproduccionesArbol` | Integrado en Catalogo |
| AVL | Cubierto | `AVL.h`, `obtenerCancionesOrdenadasPorTituloAVL`, `obtenerCancionesOrdenadasPorArtistaAVL` | Integrado en Catalogo |
| Ordenamientos avanzados | Cubierto | `Ordenamientos.h` | Uso real en Playlists y Recomendaciones |
| Lambdas | Cubierto | `GestorMusical.cpp`, `Playlist.h`, `Cancion.h` | Hay varias lambdas relevantes |
| Recursividad | Cubierto | `ArbolBinario.h`, `AVL.h`, `Grafo.h`, `Ordenamientos.h` | Evidencia clara |
| Archivos | Cubierto | `guardarEstadoCanciones`, `guardarPlaylists`, `guardarHistorial` | Persistencia simple implementada |
| Dataset grande | Cubierto | `GestorMusical::cargarDatosIniciales` | Catalogo amplio ya integrado |
| Interfaz funcional | Cubierto | `MainForm.cpp` | Modulos principales operativos |
| Integracion entre modulos | Cubierto | `GestorMusical.cpp`, `MainForm.cpp` | Las estructuras alimentan pantallas reales |
| Big O pendiente para informe | Parcial | Esta auditoria propone complejidades | Conviene pasarlo a informe final formal |
| UML pendiente para documentacion | Pendiente | No encontrado en el repositorio | Recomendado para entrega academica |

## 12. Conclusiones
Tecnica y funcionalmente, el proyecto esta **muy avanzado y bien integrado** para una entrega universitaria: no solo tiene estructuras propias, sino que estan conectadas a modulos visibles y con uso real dentro de la app.

Antes de la entrega final conviene:
- documentar mejor Big O y UML,
- preparar una explicacion clara de como cada estructura impacta una pantalla real,
- pulir algunos detalles visuales menores para que la presentacion acompañe el nivel tecnico alcanzado.

En general, la base tecnica del proyecto se ve **solida, amplia y defendible** para una rubrica que evalua estructuras, algoritmos, integracion, persistencia e interfaz.
