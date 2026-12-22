#ifndef RENDER_H
#define RENDER_H

#include <GLFW/glfw3.h>
class Render {
    public:
        Render(double xMin, double xMax, double yMin, double yMax, double zMin, double zMax);
        void run();

    private:
        double xMin;
        double xMax;
        double yMin;
        double yMax;
        double zMin;
        double zMax;
        double XYstep = 1.0;
        bool isAbove = false;
        GLFWwindow* window = nullptr;


        void drawAxes(double length = 3.0);
        void drawFrame(int width, int height);
        void setUpOpenGL(int width, int height);
        void drawGridBox();
        void drawLetters();
};

#endif
