#ifndef RENDER_H
#define RENDER_H

class Render {
    public:
        Render(double xMin, double xMax, double yMin, double yMax, double zMin, double zMax);
        void drawFrame(int width, int height);
        int setUpOpenGL();

    private:
        double xMin;
        double xMax;
        double yMin;
        double yMax;
        double zMin;
        double zMax;
        double XYstep = 1.0;
        bool isAbove = false;


        void drawAxes(double length = 3.0);
        void drawGridBox();
        void drawLetters();
};

#endif
