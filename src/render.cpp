// Autore: Edoardo Bolognini
// File: render.cpp

#include "render.h"
#include "mesh.h"
#include "tipi.h"
#include <GL/gl.h>
#include <GLFW/glfw3.h>
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>

// costruttore che inizializza le variabili del dominio:while
Render::Render(const Mesh &mesh, Domain d, const std::vector<Vertex> &v1)
    : mesh{mesh}, xMin{d.xMin}, xMax{d.xMax}, yMin{d.yMin}, yMax{d.yMax},
      zMin{mesh.getRealzMin()}, zMax{mesh.getRealzMax()},
      isAbove{mesh.getRealzMin() >= 0.0}, v{v1} {

    //estensione massima sul piano XY e lo span verticale dell'asse Z
    const double xySpan = std::max(xMax - xMin, yMax - yMin);
    const double zAxisSpan = std::max(0.0, zMax) - std::min(0.0, zMin);

    //calcolo il fattore che riporta l'altezza dell'asse Z alla scala di XY
    //escludo le funzioni costanti per evitare divisioni per 0
    if (xySpan > 0.0 && (zMax - zMin) > 1e-12) {
        autoZScale = xySpan / zAxisSpan;
    }

    //per funzioni alte distribuisco le tacchette di Z mettendone circa 10
    //su tutto l'asse
    if (zAxisSpan > 15.0 && std::isfinite(zAxisSpan)) {
        zTickStep = std::ceil(zAxisSpan / 10.0);
    }
}

// metodo che contiene il loop che disegna la finestra
void Render::run() {
    setUpOpenGL(width, height);
    double lastTime = glfwGetTime();

    // ciclo che tiene in vita la finestra finchè non viene chiusa
    while (!glfwWindowShouldClose(window)) {
        // calcolo la differenza di tempo passato tra un frame e l'altro
        const double currentTime = glfwGetTime();
        const double deltaTime = currentTime - lastTime;
        lastTime = currentTime;

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            break;
        }

        //dimensioni effettive del framebuffer
        int width = 0;
        int height = 0;
        glfwGetFramebufferSize(window, &width, &height);

        //se la finestra è minimizzata evita divisioni per 0
        //e non calcola niente
        if (width <= 0 || height <= 0) {
            glfwWaitEventsTimeout(0.1);
            continue;
        }

        //aggiorna la camera e i vari toggle in base ai tasti premuti
        processInput(deltaTime);
        // disegno il frame
        drawFrame(width, height);

        //scambia i buffer
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    //rilascia le risorse della finestra e termina GLFW
    glfwDestroyWindow(window);
    glfwTerminate();
}

// metodo che disegna il frame che poi verrà generato nel while dentro run()
void Render::drawFrame(int width, int height) {

    glViewport(0, 0, width, height);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    //mantiene le proporzioni corrette del grafico al variare delle dimensioni
    //della finestra, adattando le semilunghezze al valore dello zoom 
    const double aspect = static_cast<double>(width) / height;
    const double halfWidth = zoom * std::max(1.0, aspect);
    const double halfHeight = zoom * std::max(1.0, 1.0 / aspect);

    //estremi dell'asse Z scalati quando premo tasto Z per scalare
    //le funzioni particolarmente alte
    const double zDrawMin = std::min(0.0, zMin * zScale);
    const double zDrawMax = std::max(0.0, zMax * zScale);
    const double rx = std::max(std::abs(xMin), std::abs(xMax));
    const double ry = std::max(std::abs(yMin), std::abs(yMax));
    const double rz = std::max(std::abs(zDrawMin), std::abs(zDrawMax) + 2.0);

    //raggio della sfera che contiene tutta la scena con margine di sicurezza
    //così che funzioni alte non vengano tagliate
    const double sceneRadius = std::sqrt(rx * rx + ry * ry + rz * rz);
    const double clipDepth = std::max(20.0, sceneRadius * 1.5);

    //imposta la proiezione ortogonale simmetrica rispetto all'origine
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-halfWidth, halfWidth, -halfHeight, halfHeight, -clipDepth,
            clipDepth);

    //applica la traslazione sul piano dello schermo e rotazioni della camera
    //attorno gli assi X e Z
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslated(panX, panY, 0.0);
    glRotated(angleX, 1.0, 0.0, 0.0);
    glRotated(angleZ, 0.0, 0.0, 1.0);

    //aggiorno fromBelow determinato dall'angolo di rotazione dell'angolo X
    fromBelow = std::cos(angleX * kDegToRad) < 0.0;

    //disegna griglia a z = 0
    drawGridBox();

    //disegno il grafico della funzione f(x,y)
    drawSurface();
    //disegna il percorso della discesa del gradiente
    if (showTrajectory) {
        drawTrajectory(v);
    }

    //richiamo le funzioni che disegnano le varie componenti
    drawAxes();
    drawLetters();
    drawRefAxes(width, height);
}

// metodo che imposta le componenti di glfw3 di OpenGL
void Render::setUpOpenGL(int width, int height) {
    // Chiediamo a GLFW di stampare una diagnosi se qualcosa va storto.
    // La lambda viene chiamata da GLFW quando si verifica un errore.
    glfwSetErrorCallback([](int, const char *message) {
        std::cerr << "GLFW: " << message << '\n';
    });

    // Inizializziamo GLFW una volta sola, prima di creare qualunque finestra.
    if (glfwInit() == GLFW_FALSE) {
        throw std::runtime_error("Impossibile inizializzare GLFW");
    }

    // Richiediamo un contesto compatibile con OpenGL 2.1, perché l'esempio
    // usa la pipeline fissa e la coppia glBegin/glEnd.
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);

    // Il buffer di profondità memorizza la distanza dei frammenti già
    // disegnati e consente di gestire la visibilità delle superfici
    // sovrapposte.
    glfwWindowHint(GLFW_DEPTH_BITS, 24);

    // Parametri: larghezza, altezza, titolo, monitor, contesto da condividere.
    // I due nullptr indicano modalità finestra e nessuna condivisione.
    // Se la creazione fallisce, liberiamo le risorse riservate da glfwInit.
    window = glfwCreateWindow(width, height, "Elaboratore grafico", nullptr,
                              nullptr);
    if (!window) {
        glfwTerminate();
        throw std::runtime_error("Impossibile creare la finestra GLFW");
    }

    // Il contesto contiene lo stato usato da OpenGL. Da qui in avanti, le
    // chiamate OpenGL agiscono sul contesto di questa finestra.
    glfwMakeContextCurrent(window);

    // Lo scambio dei buffer attende un aggiornamento dello schermo.
    glfwSwapInterval(1);

    // Con il test di profondità, in posizione sovrapposta rimane visibile
    // il frammento più vicino. L'effetto emerge nell'esempio della superficie.
    glEnable(GL_DEPTH_TEST);

    // se due elementi sono alla stessa distanza lascia visibile quella
    // disegnata per ultima
    glDepthFunc(GL_LEQUAL);

    // Impostiamo il colore usato da glClear per cancellare il fotogramma.
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
}

void Render::drawAxes() {
    //disegno assi e tacchette di unità di misura assieme
    //anche alle frecce che indicano il verso positivo
    glLineWidth(2.5f);
    glColor3f(0.15f, 0.15f, 0.16f);
    glBegin(GL_LINES);
    //asse X
    glVertex3d(xMin - 0.2, 0.0, 0.0);
    glVertex3d(xMax + 0.2, 0.0, 0.0);
    glVertex3d(xMax + 0.2, 0.0, 0.0);
    glVertex3d(xMax, 0.0, 0.2);
    glVertex3d(xMax + 0.2, 0.0, 0.0);
    glVertex3d(xMax, 0.0, -0.2);

    //tacchette unitarie lungo l'asse x
    for (double i = 1; i < xMax; i++) {
        glVertex3d(i, 0.1, 0.0);
        glVertex3d(i, -0.1, 0.0);

        glVertex3d(-i, 0.1, 0.0);
        glVertex3d(-i, -0.1, 0.0);
    }

    //asse Y
    glVertex3d(0.0, yMin - 0.2, 0.0);
    glVertex3d(0.0, yMax + 0.2, 0.0);
    glVertex3d(0.0, yMax + 0.2, 0.0);
    glVertex3d(0.0, yMax, 0.2);
    glVertex3d(0.0, yMax + 0.2, 0.0);
    glVertex3d(0.0, yMax, -0.2);

    //tacchette unitarie lungo l'asse y
    for (double i = 1; i < yMax; i++) {
        glVertex3d(0.1, i, 0.0);
        glVertex3d(-0.1, i, 0.0);

        glVertex3d(0.1, -i, 0.0);
        glVertex3d(-0.1, -i, 0.0);
    }

    //asse Z calcolato sulle altezze z scalate
    const double zDrawMin = std::min(0.0, zMin * zScale);
    const double zDrawMax = std::max(0.0, zMax * zScale);

    glVertex3d(0.0, 0.0, zDrawMin);
    glVertex3d(0.0, 0.0, zDrawMax + 1.0);
    glVertex3d(0.0, 0.0, zDrawMax + 1.0);
    glVertex3d(-0.2, 0.0, zDrawMax + 0.8);
    glVertex3d(0.0, 0.0, zDrawMax + 1.0);
    glVertex3d(0.2, 0.0, zDrawMax + 0.8);

    //tacchette positive di Z 
    for (double i = zTickStep; i <= zMax; i += zTickStep) {
        glVertex3d(0.1, 0.0, i * zScale);
        glVertex3d(-0.1, 0.0, i * zScale);
    }
    //tacchette negative di Z
    for (double i = -zTickStep; i >= zMin; i -= zTickStep) {
        glVertex3d(0.1, 0.0, i * zScale);
        glVertex3d(-0.1, 0.0, i * zScale);
    }

    glEnd();
    glLineWidth(1.0f);
}

void Render::drawGridBox() {
    const double zFloor = -0.005;
    const double zGrid = -0.002;
    //pavimento grigio mostrato solo se la superficie sta sopra z = 0
    //ed è vista dall'alto
    if (isAbove && !fromBelow) {
        glDepthMask(GL_FALSE);
        glColor3f(0.95f, 0.95f, 0.96f);
        glBegin(GL_QUADS);
        glVertex3d(xMin, yMin, zFloor);
        glVertex3d(xMax, yMin, zFloor);
        glVertex3d(xMax, yMax, zFloor);
        glVertex3d(xMin, yMax, zFloor);
        glEnd();
        glDepthMask(GL_TRUE);
    }

    //linee interne della griglia con passo XYstep
    glLineWidth(1.0f);
    glColor3f(0.78f, 0.78f, 0.80f);
    glBegin(GL_LINES);
    for (double x = xMin; x <= xMax + 1e-9; x += XYstep) {
        if (x <= 1e-9 && x >= -1e-9)
            continue;
        glVertex3d(x, yMin, zGrid);
        glVertex3d(x, yMax, zGrid);
    }
    for (double y = yMin; y <= yMax + 1e-9; y += XYstep) {
        if (y <= 1e-9 && y >= -1e-9)
            continue;
        glVertex3d(xMin, y, zGrid);
        glVertex3d(xMax, y, zGrid);
    }
    glEnd();

    //contorno esterno del dominio [xMin, xMax] x [yMin, yMax]
    //bordi esterni a z = -0.002
    glLineWidth(1.5f);
    glColor3f(0.15f, 0.15f, 0.15f);
    glBegin(GL_LINES);
    glVertex3d(xMin, yMin, zGrid);
    glVertex3d(xMax, yMin, zGrid);
    glVertex3d(xMax, yMin, zGrid);
    glVertex3d(xMax, yMax, zGrid);
    glVertex3d(xMin, yMax, zGrid);
    glVertex3d(xMax, yMax, zGrid);
    glVertex3d(xMin, yMin, zGrid);
    glVertex3d(xMin, yMax, zGrid);
    glEnd();
}

// metodo che disegna i riferimenti agli assi XYZ
void Render::drawLetters() {
    glLineWidth(2.0f);
    glColor3f(0.15f, 0.15f, 0.16f);
    glBegin(GL_LINES);

    // disegna la X
    glVertex3d(xMax + 0.4, 0.0, -0.2);
    glVertex3d(xMax + 0.6, 0.0, 0.2);
    glVertex3d(xMax + 0.4, 0.0, 0.2);
    glVertex3d(xMax + 0.6, 0.0, -0.2);

    // disegna la Y
    glVertex3d(0.0, yMax + 0.4, 0.0);
    glVertex3d(0.0, yMax + 0.4, -0.2);
    glVertex3d(0.0, yMax + 0.4, 0.0);
    glVertex3d(0.2, yMax + 0.4, 0.2);
    glVertex3d(0.0, yMax + 0.4, 0.0);
    glVertex3d(-0.2, yMax + 0.4, 0.2);

    // disegna la Z sopra l'estremo sclato dell'asse Z
    const double zDrawMax = std::max(0.0, zMax * zScale);
    glVertex3d(-0.2, 0.0, zDrawMax + 1.6);
    glVertex3d(0.2, 0.0, zDrawMax + 1.6);
    glVertex3d(0.2, 0.0, zDrawMax + 1.6);
    glVertex3d(-0.2, 0.0, zDrawMax + 1.2);
    glVertex3d(-0.2, 0.0, zDrawMax + 1.2);
    glVertex3d(0.2, 0.0, zDrawMax + 1.2);
    glEnd();
    glLineWidth(1.0f);
}

// disegno un mini sistema di riferimento in alto a sinistra
void Render::drawRefAxes(int width, int height) {
    const int margin = 10;
    const int size = std::min(110, std::min(width, height) / 4);
    if (size <= 0 || height < size + margin)
        return;

    //imposta una sub-viewport in alto a sinistra
    glViewport(margin, height - size - margin, size, size);

    //salvo la proieizione principale per riusarla dopo
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(-1.5, 1.5, -1.5, 1.5, -5.0, 5.0);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glRotated(angleX, 1.0, 0.0, 0.0);
    glRotated(angleZ, 0.0, 0.0, 1.0);

    //disegno gli assi sopra tutto
    glDisable(GL_DEPTH_TEST);
    glLineWidth(2.5f);

    glBegin(GL_LINES);
    //asse X (rosso)
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex3d(0.0, 0.0, 0.0);
    glVertex3d(1.0, 0.0, 0.0);
    glVertex3d(1.0, 0.0, 0.0);
    glVertex3d(0.82, 0.12, 0.0);
    glVertex3d(1.0, 0.0, 0.0);
    glVertex3d(0.82, -0.12, 0.0);

    //asse Y (verde)
    glColor3f(0.0f, 0.75f, 0.0f);
    glVertex3d(0.0, 0.0, 0.0);
    glVertex3d(0.0, 1.0, 0.0);
    glVertex3d(0.0, 1.0, 0.0);
    glVertex3d(0.12, 0.82, 0.0);
    glVertex3d(0.0, 1.0, 0.0);
    glVertex3d(-0.12, 0.82, 0.0);

    //asse Z (blu)
    glColor3f(0.0f, 0.2f, 1.0f);
    glVertex3d(0.0, 0.0, 0.0);
    glVertex3d(0.0, 0.0, 1.0);
    glVertex3d(0.0, 0.0, 1.0);
    glVertex3d(0.12, 0.0, 0.82);
    glVertex3d(0.0, 0.0, 1.0);
    glVertex3d(-0.12, 0.0, 0.82);
    glEnd();

    //rimonto le componenti principali a come erano prima
    glLineWidth(1.0f);
    glEnable(GL_DEPTH_TEST);

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glViewport(0, 0, width, height);
}

//disegna la superficie triangolata usando una scala cromatica dal rosso (zMin)
//al blu (zMax)
void Render::drawSurface() {
    const std::vector<Triangle> &t = mesh.getTriangles();
    if (t.empty())
        return;

    const double range = zMax - zMin;
    const bool isConstant = range <= 1e-12;

    glBegin(GL_TRIANGLES);
    for (std::size_t i = 0; i < t.size(); i++) {
        // salvo i valori z dei vertici del triangolo
        double z1 = t[i].a.z;
        double z2 = t[i].b.z;
        double z3 = t[i].c.z;

        // prima di fare la normalizzazione controllo se la funzione
        // è costante, altrimenti zMax - zMin darebbe 0.0
        if (isConstant) {
            // disegno tutto con lo stesso colore
            glColor3f(0.5f, 0.5f, 0.5f);
            glVertex3d(t[i].a.x, t[i].a.y, z1*zScale);
            glVertex3d(t[i].b.x, t[i].b.y, z2*zScale);
            glVertex3d(t[i].c.x, t[i].c.y, z3*zScale);

        } else {
            // converto in float e tengo il valore nell'intervallo [0,1]
            // così che più un triangolo della funzione si trova vicino alla
            // quota minima, più il colore tenderà ad essere rosso, e viceversa
            // tenderà ad essere blu
            float color1 = static_cast<float>(
                std::max(0.0, std::min(1.0, (z1 - zMin) / range)));
            float color2 = static_cast<float>(
                std::max(0.0, std::min(1.0, (z2 - zMin) / range)));
            float color3 = static_cast<float>(
                std::max(0.0, std::min(1.0, (z3 - zMin) / range)));

            glColor3f(1.0f - color1, 0.0f, color1);
            glVertex3d(t[i].a.x, t[i].a.y, z1*zScale);
            glColor3f(1.0f - color2, 0.0f, color2);
            glVertex3d(t[i].b.x, t[i].b.y, z2*zScale);
            glColor3f(1.0f - color3, 0.0f, color3);
            glVertex3d(t[i].c.x, t[i].c.y, z3*zScale);
        }
    }
    glEnd();
}

//disegno il percorso che il descent gradient eseguito
void Render::drawTrajectory(const std::vector<Vertex> &tr) {
    if (tr.empty())
        return;

    const double zOffset = 0.03;
    int lastDrawn = -1;

    //disegno il percorso con l'unione dei punti
    glLineWidth(3.0f);
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_STRIP);
    for (std::size_t i = 0; i < tr.size(); i++) {
        double x = tr[i].x;
        double y = tr[i].y;
        double z = tr[i].z;

        //interrompo appena x, y o z escono dal dominio di visualizzazione o risultano non finite (NaN/inf)
        if (!std::isfinite(x) || !std::isfinite(y) || !std::isfinite(z) ||
            x < xMin || x > xMax || y < yMin || y > yMax) {
            if (!isOutside) {
                std::cout << "Disegno della traiettoria interrotto a causa "
                             "dell'uscita dal dominio di rappresentazione.\n"
                             "Punto: ("
                          << x << ", " << y << ", " << z << ")\n";
                isOutside = true;
            }
            break;
        }

        //scalo solo la quota z e non l'offset
        glVertex3d(x, y, z * zScale + zOffset);
        lastDrawn = static_cast<int>(i);
    }
    glEnd();

    // disegno partenza (verde) e ultimo punto visibile (giallo)
    // solo se almeno un punto rientra nel dominio
    if (lastDrawn >= 0) {
        glPointSize(20.0f);
        glEnable(GL_POINT_SMOOTH);
        glBegin(GL_POINTS);
        glColor3f(0.0f, 1.0f, 0.0f);
        glVertex3d(tr[0].x, tr[0].y, tr[0].z * zScale + zOffset);
        glColor3f(1.0f, 1.0f, 0.0f);
        glVertex3d(tr[lastDrawn].x, tr[lastDrawn].y, tr[lastDrawn].z * zScale + zOffset);
        glEnd();
        glDisable(GL_POINT_SMOOTH);
    }

    // Ripristino lo stato OpenGL
    glLineWidth(1.0f);
    glPointSize(1.0f);
}

void Render::processInput(double deltaTime) {
    const double step = deltaTime * rotationSpeed;

    // ruoto a sinistra
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        angleZ += step;
    }

    // ruoto a destra
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        angleZ -= step;
    }

    // ruoto verso su
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        angleX += step;
    }

    // ruoto verso giu
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        angleX -= step;
    }

    // premendo R si ripristina la posizione
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) {
        angleX = -55.0;
        angleZ = -20.0;
        zoom = 4.0;
        panX = 0.0;
        panY = 0.0;
        showTrajectory = true;
        tWasPressed = false;
        scaleZ = false;
        zScale = 1.0;
        zWasPressed = false;
    }

    // premendo T aggiungi/togli la traiettoria
    const bool tIsPressed = glfwGetKey(window, GLFW_KEY_T) == GLFW_PRESS;
    if (tIsPressed && !tWasPressed) {
        showTrajectory = !showTrajectory;
    }
    tWasPressed = tIsPressed;

    //zoom massimo adattivo rispetto all'ingombro corrente della scena
    const double rx = std::max(std::abs(xMin), std::abs(xMax));
    const double ry = std::max(std::abs(yMin), std::abs(yMax));
    const double rz = std::max(std::abs(zMin * zScale), std::abs(zMax * zScale) + 2.0);
    const double maxZoom = std::max(10.0, std::max({rx, ry, rz}) * 1.5);

    // premendo I si fa uno zoom del grafico
    if (glfwGetKey(window, GLFW_KEY_I) == GLFW_PRESS) {
        zoom = std::max(0.5, zoom * (1.0 - deltaTime * 1.5));
    }

    // premendo O si fa un "dezoom" del grafico
    if (glfwGetKey(window, GLFW_KEY_O) == GLFW_PRESS) {
        zoom = std::min(maxZoom, zoom * (1.0 + deltaTime * 1.5));
    }

    // premendo la freccetta sinistra traslo a sinistra
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
        panX += deltaTime * panSpeed * (zoom / 4.5);
    }

    // premendo la freccetta destra traslo a destra
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
        panX -= deltaTime * panSpeed * (zoom / 4.5);
    }

    // premendo la freccetta su traslo in su
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
        panY -= deltaTime * panSpeed * (zoom / 4.5);
    }

    // premendo la freccetta giu traslo in giu
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
        panY += deltaTime * panSpeed * (zoom / 4.5);
    }

    const bool zIsPressed = glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS;
    if (zIsPressed && !zWasPressed) {
        scaleZ = !scaleZ;
        zScale = scaleZ ? autoZScale : 1.0;
        if (scaleZ) {
            std::cout << "Scala asse Z attivata (fattore: " << zScale << ");"
                      << "\n";
        } else {
            std::cout << "Scala z disattivata (fattore: 1:1)" << "\n";
        }
    }
    zWasPressed = zIsPressed;
}
