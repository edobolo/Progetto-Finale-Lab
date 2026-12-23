#include "render.h"
#include <GL/gl.h>
#include <GLFW/glfw3.h>
#include <algorithm>
#include <iostream>
#include <stdexcept>

//costruttore che inizializza le variabili del dominio:while
Render::Render(double xMin, double xMax, double yMin, double yMax, double zMin,
               double zMax)
    : xMin{xMin}, xMax{xMax}, yMin{yMin}, yMax{yMax}, zMin{zMin}, zMax{zMax} {}

// metodo che contiene il loop che disegna la finestra
void Render::run() {
    setUpOpenGL(900, 700);
    double lastTime = glfwGetTime();

    while (!glfwWindowShouldClose(window)) {
        const double currentTime = glfwGetTime();
        const double deltaTime = currentTime - lastTime;
        lastTime = currentTime;

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            break;
        }

        int width = 0;
        int height = 0;
        glfwGetFramebufferSize(window, &width, &height);

        if (width <= 0 || height <= 0) {
            glfwWaitEventsTimeout(0.1);
            continue;
        }

        processInput(deltaTime);
        drawFrame(width, height);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
}

// metodo che disegna il frame che poi verrà generato nel while dentro run()
void Render::drawFrame(int width, int height) {
    glViewport(0, 0, width, height);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    const double aspect = static_cast<double>(width) / height;
    const double halfWidth = zoom * std::max(1.0, aspect);
    const double halfHeight = zoom * std::max(1.0, 1.0 / aspect);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-halfWidth, halfWidth, -halfHeight, halfHeight, -10.0, 10.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslated(panX, panY, 0.0);
    glRotated(angleX, 1.0, 0.0, 0.0);
    glRotated(angleZ, 0.0, 0.0, 1.0);

    glDepthMask(GL_FALSE);
    drawGridBox();
    glDepthMask(GL_TRUE);

    //qui ci va il codice per disegnare funzione

    //richiamo le funzioni che disegnano le varie componenti
    drawAxes();
    drawLetters();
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

    // Impostiamo il colore usato da glClear per cancellare il fotogramma.
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
}

void Render::drawAxes() {
    // disegno assi e tacchette di unità di misura assieme 
    // anche alle frecce che indicano il verso positivo
    glLineWidth(2.3f);
    glColor3f(0.15f, 0.15f, 0.16f);
    glBegin(GL_LINES);
    //asse X
    glVertex3d(xMin - 0.2, 0.0, 0.0);
    glVertex3d(xMax + 0.2, 0.0, 0.0);
    glVertex3d(xMax + 0.2, 0.0, 0.0);
    glVertex3d(xMax, 0.0, 0.2);
    glVertex3d(xMax + 0.2, 0.0, 0.0);
    glVertex3d(xMax, 0.0, -0.2);

    for (double i = 1; i < xMax; i++) {
        glVertex3d(i, 0.07, 0.0);
        glVertex3d(i, -0.07, 0.0);

        glVertex3d(-i, 0.07, 0.0);
        glVertex3d(-i, -0.07, 0.0);
    }

    //asse Y
    glVertex3d(0.0, yMin - 0.2, 0.0);
    glVertex3d(0.0, yMax + 0.2, 0.0);
    glVertex3d(0.0, yMax + 0.2, 0.0);
    glVertex3d(0.0, yMax, 0.2);
    glVertex3d(0.0, yMax + 0.2, 0.0);
    glVertex3d(0.0, yMax, -0.2);

    for (double i = 1; i < yMax; i++) {
        glVertex3d(0.07, i, 0.0);
        glVertex3d(-0.07, i, 0.0);

        glVertex3d(0.07, -i, 0.0);
        glVertex3d(-0.07, -i, 0.0);
    }

    //asse Z
    if (!isAbove) {
        glVertex3d(0.0, 0.0, zMin);
        glVertex3d(0.0, :width0.0, zMax);
    } else {
        glVertex3d(0.0, 0.0, 0.0);
        glVertex3d(0.0, 0.0, zMax);
    }
    glVertex3d(0.0, 0.0, zMax);
    glVertex3d(-0.2, 0.0, zMax - 0.2);
    glVertex3d(0.0, 0.0, zMax);
    glVertex3d(0.2, 0.0, zMax - 0.2);

    for (double i = 1; i < zMax; i++) {
        glVertex3d(0.07, 0.0, i);
        glVertex3d(-0.07, 0.0, i);

        if (!isAbove) {
            glVertex3d(0.07, 0.0, -i);
            glVertex3d(-0.07, 0.0, -i);
        }
    }

    glEnd();
}

void Render::drawGridBox() {
    //quando la funzione ha z>0 disegno il pavimento di colore grigio/trasparente
    if (isAbove) {
        glColor3f(0.95f, 0.95f, 0.96f);
        glBegin(GL_QUADS);
        glVertex3d(xMin, yMin, zMin);
        glVertex3d(xMax, yMin, zMin);
        glVertex3d(xMax, yMax, zMin);
        glVertex3d(xMin, yMax, zMin);
        glEnd();
    }

    // griglia
    glLineWidth(1.0f);
    glColor3f(0.78f, 0.78f, 0.80f);
    glBegin(GL_LINES);
    // linee costanti in x
    for (double x = xMin; x <= xMax + 1e-9; x += XYstep) {
        glVertex3d(x, yMin, zMin);
        glVertex3d(x, yMax, zMin);
    }

    // linee costanti in y
    for (double y = yMin; y <= yMax + 1e-9; y += XYstep) {
        glVertex3d(xMin, y, zMin);
        glVertex3d(xMax, y, zMin);
    }
    glEnd();

    // bordi esterni
    glLineWidth(1.5f);
    glColor3f(0.15f, 0.15f, 0.15f);
    glBegin(GL_LINES);
    // Asse X (in basso davanti)
    glVertex3d(xMin, yMin, zMin);
    glVertex3d(xMax, yMin, zMin);
    // Asse Y (a destra in basso)
    glVertex3d(xMax, yMin, zMin);
    glVertex3d(xMax, yMax, zMin);
    // Asse X (in basso dietro)
    glVertex3d(xMin, yMax, zMin);
    glVertex3d(xMax, yMax, zMin);
    // Asse Y (a sinistra in basso)
    glVertex3d(xMin, yMin, zMin);
    glVertex3d(xMin, yMax, zMin);
    glEnd();
}

// metodo che disegna i riferimenti agli assi XYZ
void Render::drawLetters() {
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

    // disegna la Z
    glVertex3d(-0.2, 0.0, zMax + 0.6);
    glVertex3d(0.2, 0.0, zMax + 0.6);
    glVertex3d(0.2, 0.0, zMax + 0.6);
    glVertex3d(-0.2, 0.0, zMax + 0.2);
    glVertex3d(-0.2, 0.0, zMax + 0.2);
    glVertex3d(0.2, 0.0, zMax + 0.2);

    glEnd();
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
        zoom = 4.5;
        panX = 0.0;
        panY = 0.0;
    }

    // premendo I si fa uno zoom del grafico
    if (glfwGetKey(window, GLFW_KEY_I) == GLFW_PRESS) {
        if (zoom <= 0.5)
            return;
        zoom -= std::abs(step * zoomSpeed);
    }

    // premendo O si fa un "dezoom" del grafico
    if (glfwGetKey(window, GLFW_KEY_O) == GLFW_PRESS) {
        if (zoom >= 10.0)
            return;
        zoom += std::abs(step * zoomSpeed);
    }

    //premendo la freccetta sinistra traslo a sinistra
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
        panX += deltaTime * panSpeed * (zoom / 4.5);
    }

    //premendo la freccetta destra traslo a destra
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
        panX -= deltaTime * panSpeed * (zoom / 4.5);
    }

    //premendo la freccetta su traslo in su
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
        panY -= deltaTime * panSpeed * (zoom / 4.5);
    }

    //premendo la freccetta giu traslo in giu
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
        panY += deltaTime * panSpeed * (zoom / 4.5);
    }
}
