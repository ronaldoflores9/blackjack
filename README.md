# Blackjack Game - GUI Version

Un juego de Blackjack con interfaz gráfica usando SFML 3.0.

## Características

- 🎮 Interfaz gráfica completa con SFML
- 🃏 Cartas visuales con colores según el palo
- 💰 Sistema de apuestas y bankroll
- 📊 Estadísticas guardadas automáticamente
- 🎯 Todas las reglas clásicas del Blackjack

## Requisitos

- macOS (o Linux/Windows con adaptaciones)
- SFML 3.0+
- Compilador C++17 (clang++ o g++)
- pkg-config

## Instalación de SFML (macOS)

```bash
brew install sfml
```

## Compilación

```bash
make clean
make
```

## Ejecución

```bash
./bin/blackjack
```

## Cómo Jugar

1. Ingresa tu nombre cuando se te pida (en la terminal)
2. Se abrirá una ventana gráfica de 1200x800 píxeles
3. Haz clic en el botón para apostar
4. Escribe tu apuesta y presiona Enter
5. Usa los botones HIT y STAND para jugar
6. Al final de cada mano, haz clic en "Nueva Ronda"

## Reglas del Blackjack

- **Objetivo**: Llegar lo más cerca posible a 21 sin pasarte
- **Valores de las cartas**:
  - Números: su valor nominal (2-10)
  - Figuras (J, Q, K): valen 10
  - As: vale 11, o 1 si 11 te haría pasar de 21
- **Blackjack**: As + carta de 10 en las primeras dos cartas (paga 3:2)
- **Dealer**: Se queda en 17 o más, debe robar en 16 o menos
- **Bust**: Si te pasas de 21, pierdes automáticamente

## Controles

- **Mouse**: Haz clic en los botones
- **Teclado**: Escribe números para apostar
- **Enter**: Confirma la apuesta
- **Escape**: Cancela la entrada de apuesta

## Archivos

- `data/stats.txt` - Estadísticas guardadas (se crea automáticamente)
- `bin/blackjack` - Ejecutable del juego

## Estructura del Proyecto

```
blackjack/
├── bin/              # Ejecutables compilados
├── data/             # Datos del juego (estadísticas)
├── include/          # Headers (.hpp)
├── src/              # Implementaciones (.cpp)
├── main.cpp          # Punto de entrada
├── Makefile          # Build system
└── README.md         # Este archivo
```

## Limpieza

```bash
make clean
```

## Notas Técnicas

- Usa SFML 3.0 (con nueva API de eventos)
- Guarda estadísticas persistentes entre sesiones
- Interfaz de 60 FPS
- Sistema de mensajes temporales para feedback
- Animaciones del dealer con delays

¡Disfruta el juego! 🎰
