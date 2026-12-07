#include "ComplexPlane.h"
#include <cmath>
#include <sstream>

ComplexPlane::ComplexPlane(int pixelWidth, int pixelHeight)
{
    m_pixel_size = {pixelWidth, pixelHeight};
    m_aspectRatio = static_cast<float>(pixelHeight) / pixelWidth;

    m_plane_center = {0, 0};
    m_mouseLocation = {0, 0};

    m_plane_size = {BASE_WIDTH, BASE_HEIGHT * m_aspectRatio};

    m_zoomCount = 0;
    m_state = State::CALCULATING;

    m_vArray.setPrimitiveType(Points);
    m_vArray.resize(pixelWidth * pixelHeight);
}

void ComplexPlane::draw(RenderTarget& target,
                        RenderStates states) const
{
    target.draw(m_vArray, states);
}

void ComplexPlane::updateRender()
{
    if (m_state == State::CALCULATING)
    {
        for (int i = 0; i < m_pixel_size.y; i++)
        {
            for (int j = 0; j < m_pixel_size.x; j++)
            {
                int index = j + i * m_pixel_size.x;

                m_vArray[index].position =
                    {static_cast<float>(j),
                     static_cast<float>(i)};

                Vector2f coord = mapPixelToCoords({j, i});

                size_t count = countIterations(coord);

                Uint8 r, g, b;

                iterationsToRGB(count, r, g, b);

                m_vArray[index].color = Color(r, g, b);
            }
        }

        m_state = State::DISPLAYING;
    }
}

void ComplexPlane::zoomIn()
{
    m_zoomCount++;

    float scale = pow(BASE_ZOOM, m_zoomCount);

    m_plane_size = {
        BASE_WIDTH * scale,
        BASE_HEIGHT * m_aspectRatio * scale
    };

    m_state = State::CALCULATING;
}

void ComplexPlane::zoomOut()
{
    m_zoomCount--;

    float scale = pow(BASE_ZOOM, m_zoomCount);

    m_plane_size = {
        BASE_WIDTH * scale,
        BASE_HEIGHT * m_aspectRatio * scale
    };

    m_state = State::CALCULATING;
}

void ComplexPlane::setCenter(Vector2i mousePixel)
{
    m_plane_center = mapPixelToCoords(mousePixel);

    m_state = State::CALCULATING;
}

void ComplexPlane::setMouseLocation(Vector2i mousePixel)
{
    m_mouseLocation = mapPixelToCoords(mousePixel);
}

void ComplexPlane::loadText(Text& text)
{
    stringstream ss;

    ss << "Mandelbrot Set\n";
    ss << "Center: (" << m_plane_center.x
       << ", " << m_plane_center.y << ")\n";

    ss << "Cursor: (" << m_mouseLocation.x
       << ", " << m_mouseLocation.y << ")\n";

    ss << "Left-click to Zoom in\n";
    ss << "Right-click to Zoom out";

    text.setString(ss.str());
}

size_t ComplexPlane::countIterations(Vector2f coord)
{
    complex<double> c(coord.x, coord.y);
    complex<double> z = c;

    size_t count = 0;

    while (abs(z) <= 2.0 && count < MAX_ITER)
    {
        z = z * z + c;
        count++;
    }

    return count;
}

void ComplexPlane::iterationsToRGB(size_t count,
                                  Uint8& r,
                                  Uint8& g,
                                  Uint8& b)
{
    if (count == MAX_ITER)
    {
        r = 0;
        g = 0;
        b = 0;
    }
    else if (count < 13)
    {
        r = 100 - count * 7;
        g = 0;
        b = 255;
    }
    else if (count < 26)
    {
        r = 0;
        g = (count - 13) * 19;
        b = 255;
    }
    else if (count < 39)
    {
        r = 0;
        g = 255;
        b = 255 - (count - 26) * 19;
    }
    else if (count < 52)
    {
        r = (count - 39) * 19;
        g = 255;
        b = 0;
    }
    else
    {
        r = 255;
        g = 255 - (count - 52) * 20;
        b = 0;
    }
}

Vector2f ComplexPlane::mapPixelToCoords(Vector2i mousePixel)
{
    float x =
        (static_cast<float>(mousePixel.x) / m_pixel_size.x)
        * m_plane_size.x
        + m_plane_center.x - m_plane_size.x / 2.0f;

    float y =
        (1.0f - static_cast<float>(mousePixel.y) / m_pixel_size.y)
        * m_plane_size.y
        + m_plane_center.y - m_plane_size.y / 2.0f;

    return {x, y};
}
