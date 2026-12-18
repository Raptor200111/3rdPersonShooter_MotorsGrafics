# Motores Gráficos — Alvar Dalda (R3)

He hecho este proyecto en UE5.8 (Blueprints + C++), partiendo de lo ya jugable de R2. Aquí resumo cómo he montado el nivel y la ambientación, contrastándolo con el temario (T7) y el enunciado R3. El vídeo de demostración que pide el enunciado está aquí: [Youtube](https://youtu.be/v1wGoN5ZCwA).

El README de la R2 sigue estando en el repo pero en otro fichero: [README_R2.md](README_R2.md).

---

## Dos mapas

Hay dos mapas diferenciados:

- **`Lvl_R3_Blocking`** — layout en geometría BSP (el mockup inicial): [`Content/MyGame/Maps/Lvl_R3_Blocking.umap`](Content/MyGame/Maps/Lvl_R3_Blocking.umap).
- **`Lvl_R3_Play`** — el mismo recorrido ya decorado, con gameplay y ambientación: [`Content/MyGame/Maps/Lvl_R3_Play.umap`](Content/MyGame/Maps/Lvl_R3_Play.umap).

En ambos he puesto el **BP del player** y un **teletransportador** al final que te lleva otra vez al principio del nivel. Desde la zona de spawn no se puede llegar a ese teleporter “hacia atrás”: solo tiene sentido al acabar el recorrido.

---

## Layout del nivel

El mapa está pensado como un recorrido corto con ritmo claro:

1. **Zona de spawn** — empiezas aquí, sin combate todavía.
2. **Primera zona de combate** — encuentro con el enemigo-cubo de la R2, con obstáculos para cubrirte / pelear entre columnas.
3. **Pasillo de respiro** — un tramo más calmado entre encuentros.
4. **Segunda zona de combate** — otro spawner / enemigo de la R2, con su zona de parkour.
5. **Final** — cierre del nivel y teleporter de vuelta al inicio.

La idea es que no sea todo pelea seguida: hay un momento para respirar entre las dos arenas.

---

## Decoración (Infinity Pack)

Para el mapa jugable he usado sobre todo los recursos del **Infinity Blade Grasslands** (el pack del curso): suelos, ruinas, arcos, etc. No he buscado un nivel hiperrealista; he priorizado que se lea bien el espacio y que se note el paso del blocking al mapa “vestido”.

Como detalle de ambiente he metido la **hoguera** del ejemplo de Juan (partículas + sonido con attenuation + luz puntual): se oye al acercarte y aporta un poco de calor visual en la escena.

---

## Ambientación: día/noche y lluvia

La ambientación la controlo con un actor en C++ (`AtmosphereController` / `BP_Atmosphere`) colocado en `Lvl_R3_Play`.

### Ciclo día/noche

La **Directional Light** da una vuelta completa (órbita de 360°) a lo largo de un día de juego configurable. Según la elevación del sol interpolo intensidad y color de la luz, la niebla (`Exponential Height Fog`) y el `Sky Light`, para que la transición se note sin saltos bruscos. Por la noche subo un poco el fill del cielo para que siga siendo jugable.

### Lluvia

La lluvia es un sistema **Niagara** (`NG_Rain`, a partir de la plantilla Fountain con los ajustes del Tema7-Parte4: caja grande encima del jugador, muchas partículas y velocidad hacia abajo). El controlador la activa de forma **aleatoria** (tramos secos y tramos de lluvia). Mientras llueve, el Niagara sigue al player y subo la densidad de la niebla para que el ambiente se note más cerrado.
