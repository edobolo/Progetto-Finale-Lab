========================================================================
Progetto finale - Discesa del gradiente (Laboratorio di Programmazione)
========================================================================

Contributo dei componenti del gruppo:
- Marco Pastore: tipi.h, input_cli.h, input_cli.cpp, main.cpp
- Dillon Dias: funzione.h, funzione.cpp, discesa.h, discesa.cpp
- Edoardo Bolognini: mesh.h, mesh.cpp, render.h, render.cpp

Note:
- La classe Mesh accetta la funzione da campionare come
  const std::function<double(double, double)>& invece di includere
  direttamente exprtk.hpp. In questo modo i tempi di compilazione restano
  contenuti e la generazione della mesh rimane indipendente dalla libreria di parsing

- Durante il campionamento del valore z vengono esclusi i vertici con valore
  non finito (NaN/inf) tramite std::infinite, togliendo ogni triangolo che contiene almeno
  un vertice non valido. Se nessun triangolo risulta valido, zMin e zMax vengono impostati a 0.0
  per mantenere coerente il disegno degli assi. Ci possono essere delle discrepanze con le rappresentazioni
  delle funzioni con radice quadrata rispetto a come dovrebbero essere rappresentate, mostrando bordi seghettati
  che dipendono dai valori di Nx e Ny. Questo perché per queste funzioni viene rappresentata la sola calotta 
  superiore (z >= 0) e i bordi hanno derivata verticale e questo mette in difficoltà la logica del mesh con valori
  Nx e Ny piccoli.

- La visualizzazione usa la pipeline fissa OpenGL 2.1 con depth test e proiezione ortogonale. La traiettoria
  della discesa del gradiente viene disegnata con GL_LINE_STRIP e i punti di partenza (verde) e arrivo (giallo) 
  con GL_POINTS. Se un punto esce dal dominio di visualizzazione [xMin, xMax] x [yMin, yMax], il disegno della linea
  viene interrotto all'ultimo punto visibile e viene stampato un avviso a terminale (una sola volta).

- Controlli della finestra grafica:
  W / A / S / D  : rotazione attorno agli assi X e Z
  Frecce         : spostamento (pan) lungo X e Y
  I / O          : Zoom In / Zoom Out
  T              : mostra / nasconde la traiettoria
  R              : ripristina la visuale predefinita
  Esc            : chiude la finestra


- Per Compilare ed Eseguire:
    Con CMake:
    cmake -B build
    cmake --build build
    ./build/progetto_finale

    Oppure direttamente con g++:
    g++ -std=c++11 -Wall -Wextra -Iinclude -Iextern/include src/main.cpp src/input_cli.cpp src/funzione.cpp src/discesa.cpp src/mesh.cpp src/render.cpp -lglfw -lGL -o progetto_finale
    ./progetto_finale

