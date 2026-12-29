========================================================================
Progetto finale - Discesa del gradiente (Laboratorio di Programmazione)
========================================================================

Contributo dei componenti del gruppo:
- Marco Pastore: tipi.h, input_cli.h, input_cli.cpp, main.cpp
- Dillon Dias: funzione.h, funzione.cpp, discesa.h, discesa.cpp
- Edoardo Bolognini: mesh.h, mesh.cpp, render.h, render.cpp

Note:
- L'input dall'utente può essere dato sia da riga di comando che da stdin perché in punti diversi della traccia
  si fa riferimento a entrambe le modalità.
  Nel caso si scegliesse stdin viene avviata una modalità interattiva che controlla all'istante i parametri inseriti
  (ad eccezione dell'espressione matematica, che verrà verificata dopo). Nel caso siano non validi lo segnala
  all'utente e chiede nuovamente di inserire un parametro. Si può uscire da questa modalità (e terminare così il programma)
  in ogni momento con il comando 'q' (che ignora la differenza tra maiuscola e minuscola e gli spazi superflui).

- La classe Mesh accetta la funzione da campionare come
  const std::function<double(double, double)>& invece di includere
  direttamente exprtk.hpp. In questo modo i tempi di compilazione restano
  contenuti e la generazione della mesh rimane indipendente dalla libreria di parsing

- Durante il campionamento del valore z vengono esclusi i vertici con valore
  non finito (NaN/inf) tramite std::isfinite, togliendo ogni triangolo che contiene almeno
  un vertice non valido. Se nessun triangolo risulta valido, zMin e zMax vengono impostati a 0.0
  per mantenere coerente il disegno degli assi. Ci possono essere delle discrepanze con le rappresentazioni
  delle funzioni con radice quadrata rispetto a come dovrebbero essere rappresentate, mostrando bordi seghettati
  che dipendono dai valori di Nx e Ny. Questo perché per queste funzioni viene rappresentata la sola calotta 
  superiore (z >= 0) e i bordi hanno derivata verticale e questo mette in difficoltà la logica del mesh con valori
  Nx e Ny piccoli.

- Per visualizzare l’interfaccia grafica, una volta inseriti i vari parametri e stampati gli output, bisogna premere il tasto ‘Invio’.

- La visualizzazione usa la pipeline fissa OpenGL 2.1 con depth test e proiezione ortogonale. La traiettoria
  della discesa del gradiente viene disegnata con GL_LINE_STRIP e i punti di partenza (verde) e arrivo (giallo) 
  con GL_POINTS. Se un punto esce dal dominio di visualizzazione [xMin, xMax] x [yMin, yMax], il disegno della linea
  viene interrotto all'ultimo punto visibile e viene stampato un avviso a terminale (una sola volta).

- Il colore della funzione va dal rosso, punti con valore z basso, al blu, punti con valore z alto. Mentre per i punti di inizio e fine
  discesa del gradiente il punto verde indica l'inizio x0 e y0, mentre il punto giallo il punto di fine raggiunto dalla discesa del gradiente 

- Per agevolare la lettura delle funzioni con escursione verticale molto diversa rispetto al dominio XY (come Himmelblau o funzioni molto piatte),
  il tasto 'Z' attiva o disattiva la scala automatica dell'asse Z. All'avvio del programma usa sempre la scala reale 1:1; attivando la scala, la sola coordinata
  Z visualizzata (superficie, traiettoria, asse ed etichetta) viene moltiplicata per un fattore che riporta l'estensione dell'asse Z alla scala del
  piano XY, stampando il fattore applicato a terminale. Per le funzioni costanti il fattore rimane invariato (1:1).

- Controlli della finestra grafica:
  W / A / S / D  : rotazione attorno agli assi X e Z
  Frecce         : spostamento (pan) lungo X e Y
  I / O          : Zoom In / Zoom Out
  T              : mostra / nasconde la traiettoria
  Z              : attiva / disattiva la scala automatica dell'asse Z (1:1 / proporzionata a XY)
  R              : ripristina la visuale predefinita e la scala 1:1
  Esc            : chiude la finestra

- Dipendenze:
    OpenGL e GLFW devono essere installati sul sistema (già presenti sulla VM del corso)

- Per Compilare:
    Con CMake:
    cmake -B build
    cmake --build build

    Oppure direttamente con g++:
    g++ -std=c++11 -O2 -Wall -Wextra -Iinclude -Iextern/include src/main.cpp src/input_cli.cpp src/funzione.cpp src/discesa.cpp src/mesh.cpp src/render.cpp -lglfw -lGL -o progetto_finale
   
- Per Eseguire (sostituire ./build/progetto_finale con ./progetto_finale se compilato con g++):
    Modalità interattiva (da stdin):
    ./build/progetto_finale

    Oppure da riga di comando:
    ./build/progetto_finale "<expr>" <x0> <y0> <passo> <soglia> <maxAggiornamenti> <xMin> <xMax> <yMin> <yMax>

- File di esempio inclusi in esempi/:
  (contengono i 10 parametri in ordine e una riga vuota per confermare 'Invio')
  Per utilizzare questi file, si lancia il programma seguito dal simbolo '<' per reindirizzare lo standard input e dal percorso 
  del file della funzione che si vuole testare. Esempio: ./build/progetto_finale < esempi/paraboloide.txt)
  N.B.: se si modificano o creano nuovi file di testo da reindirizzare, inserire solo parametri validi e la riga vuota finale per aprire la grafica:
  in caso di errore, la modalità interattiva legge le righe successive del file come nuovi tentativi, disallineando gli input.
  
  paraboloide.txt         : x^2 + y^2                           (minimo globale in (0, 0))
  sella.txt               : x^2 - y^2                           (punto di sella e uscita dal dominio)
  periodica.txt           : sin(x) + cos(y)                     (minimi multipli)
  himmelblau.txt          : (x^2 + y - 11)^2 + (x + y^2 - 7)^2  (più minimi locali, quota elevata)
  picco_buca.txt          : x * exp(-(x^2 + y^2))               (escursione ridotta su z)
  tutta_negativa.txt      : -exp(-(x^2 + y^2)) - 2              (superficie interamente con z < 0)
  logaritmica_radiale.txt : log(1 + x^2 + y^2)                  (crescita logaritmica radiale, unico minimo in (0, 0))
  costante.txt            : 2                                    (funzione costante, arresto immediato) 
