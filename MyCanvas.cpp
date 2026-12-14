#include "MyCanvas.h"
#include <iostream>
#include <cmath>
#include <algorithm>
#include <cstdlib>

MyCanvas::MyCanvas()
    : _hasCircle(false),
    _waitingForRadius(false),
    _centerX(0),
    _centerY(0),
    _radius(0)
{
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::display()
{
    clear();

    // Calculate grid spacing
    float stepX = _width / 21.0f;
    float stepY = _height / 21.0f;

    // Draw 20 x 20 gray grid points
    for (int row = 0; row < 20; ++row)
    {
        for (int col = 0; col < 20; ++col)
        {
            int x = static_cast<int>((col + 1) * stepX);
            int y = static_cast<int>((row + 1) * stepY);

            drawPoint(x, y, 127, 127, 127);
        }
    }

    // Draw the circle results if a circle is complete
    if  (_hasCircle || _waitingForRadius)
    {
        // Half diagonal of a grid cell
        float tolerance = 0.5f * std::sqrt(
            stepX * stepX + stepY * stepY);

        int innerRadius = std::max(
            0, static_cast<int>(_radius - tolerance));

        int outerRadius = static_cast<int>(
            std::ceil(_radius + tolerance));

        // Highlight grid points near the circle boundary
        for (int row = 0; row < 20; ++row)
        {
            for (int col = 0; col < 20; ++col)
            {
                int x = static_cast<int>((col + 1) * stepX);
                int y = static_cast<int>((row + 1) * stepY);

                float dx = x - _centerX;
                float dy = y - _centerY;

                float distance = std::sqrt(dx * dx + dy * dy);

                if (distance >= innerRadius &&
                    distance <= outerRadius)
                {
                    drawPoint(x, y, 0, 0, 225);
                }
            }
        }

        // Thin red boundary circles
        glLineWidth(1.0f);
        drawCircle(_centerX, _centerY, outerRadius, 255, 0, 0);
        drawCircle(_centerX, _centerY, innerRadius, 255, 0, 0);

        // Thick blue original circle
        glLineWidth(3.0f);
        drawCircle(_centerX, _centerY, _radius, 0, 0, 255);

        glLineWidth(1.0f);
    }

    // Show the selected centre while waiting for radius
    if (_waitingForRadius)
    {
        drawPoint(_centerX, _centerY, 0, 0, 225);
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON)
    {
        if (state == GLUT_DOWN)
        {
            _centerX = x;
            _centerY = y;
            _radius = 0;

            _hasCircle = false;
            _waitingForRadius = true;
        }
        else if (state == GLUT_UP && _waitingForRadius)
        {
            float dx = x - _centerX;
            float dy = y - _centerY;

            _radius = static_cast<int>(
                std::sqrt(dx * dx + dy * dy) + 0.5f);

            _hasCircle = true;
            _waitingForRadius = false;
        }

        refresh();
    }
}
void MyCanvas::onMouseMove(int x, int y)
{
    if (_waitingForRadius)
    {
        float dx = x - _centerX;
        float dy = y - _centerY;

        _radius = static_cast<int>(
            std::sqrt(dx * dx + dy * dy) + 0.5f);

        refresh();
    }
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    std::cout << "Keyboard: " << key << std::endl;

    switch (key)
    {
    case 27: // ESC
        exit(0);
        break;

    case 'r':
    case 'R':
        // Reset the circle
        _hasCircle = false;
        _waitingForRadius = false;
        _radius = 0;
        refresh();
        break;

    default:
        break;
    }

    refresh();
}