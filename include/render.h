/* Autore: Edoardo Bolognini
 * File: render.h
 * Dichiarazione della classe Render. Definisce l'interfaccia grafica
 * basata su GLFW e pipeline fissa per disegnare superficie, griglia,
 * assi cartesiani, traiettoria e camera interattiva.
*/

#ifndef RENDER_H
#define RENDER_H

#include <GLFW/glfw3.h>
#include "mesh.h"

class Render {
    public:
        Render(const Mesh& mesh, Domain d, const std::vector<Vertex>& v1);
        void run();

    private:
        const Mesh& mesh;
        double xMin;
        double xMax;
        double yMin;
        double yMax;
        double zMin;
        double zMax;
        double XYstep = 1.0;
        double zScale = 1.0;
        double autoZScale = 1.0;
        double zTickStep = 1.0;
        double angleX = -55.0;
        double angleZ= -20.0;
        double rotationSpeed = 60.0;
        double zoom = 4.0;
        double zoomSpeed = 0.1;
        double panX = 0.0;
        double panY = 0.0;
        double panSpeed = 5.0;
        int width = 900;
        int height = 700;
        bool isAbove = true;
        bool fromBelow = false;
        bool showTrajectory = true;
        bool scaleZ = false;
        bool zWasPressed = false;
        bool tWasPressed = false;
        bool isOutside = false;
        const double kDegToRad = 3.14159265358979323846 / 180.0;
        const std::vector<Vertex>& v;
        GLFWwindow* window = nullptr;

        //disegna gli assi e le sue componenti
        void drawAxes();

        //disegna il frame che viene aggiornato di volta in volta
        void drawFrame(int width, int height);
        
        //imposta la finestra con OpenGL
        void setUpOpenGL(int width, int height);
        
        //disegno la griglia alla base
        void drawGridBox();

        //disegna le lettere del sistema di riferimento XYZ
        void drawLetters();

        //disegna piccolo sistema di riferimento
        void drawRefAxes(int width, int height);
        
        //disegna il grafico della funzione
        void drawSurface();
        
        //disegna traiettoria
        void drawTrajectory(const std::vector<Vertex>& tr);

        //controlla e aggiorna i valori di angolo, zoom e spostamento
        //quando vengono premuti dei tasti particolari:
        //WASD: per ruotare attorno agli assi X e Z
        //Le frecce: per spostarsi lungo l'asse X e Y
        //I: per fare Zoom In
        //O: per fare Zoom Out
        //R: per ripristinare alla visuale predefinita
        //T: per togliere/aggiungere la traiettoria
        //Z: scala l'asse z di un fattore zScale
        void processInput(double deltaTime);
};

#endif
