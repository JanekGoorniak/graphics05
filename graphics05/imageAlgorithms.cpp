#include <utility>
#include <cmath>
#include "imageAlgorithms.h"
//#include <cstdio>

// class Line
// {
//     Point start, end;
//     int dY, dX, d, bi, ai, x, y;
// public:
//     Line(Point start, Point end);
//     Point nextPoint();
// };

// class Circle
// {
//     Point center;
//     int radius;
//     double delta, theta;
// public:
//     Circle(Point center, int radius);
//     Point nextPoint();
// };

Line::Line(Point start, Point end)
{
    this->start = start;
    this->end = end;
    this->dY = abs(end.second - start.second);
    this->dX = abs(end.first - start.first);
    if(dX>dY)
    {
        this->d = 2*dY - dX;
        this->bi = 2*(dY - dX);
        this->ai = 2*dY;
    }
    else
    {   
        this->d = 2*dX - dY;
        this->bi = 2*(dX - dY);
        this->ai = 2*dX;
    }
    this->x = this->start.first;
    this->y = this->start.second;
}

Point Line::nextPoint()
{
    if(x == end.first && y == end.second)
        return {x, y};
    if(dX>dY)
    {
        if(start.first < end.first)
        {
            if(start.second < end.second) //right-up
            {               
                if(d >= 0)
                {
                    d += bi;
                    y++;
                }
                else
                {
                    d += ai;
                }
                x++;
                return {x, y};
            }
            else //right-down
            {
                if(d >= 0)
                {
                    d += bi;
                    y--;
                }
                else
                {
                    d += ai;
                }
                x++;
                return {x, y};
            }
        }
        else
        {
            if(start.second < end.second) //left-up
            {               
                if(d >= 0)
                {
                    d += bi;
                    y++;
                }
                else
                {
                    d += ai;
                }
                x--;
                return {x, y};
            }
            else //left-down
            {
                if(d >= 0)
                {
                    d += bi;
                    y--;
                }
                else
                {
                    d += ai;
                }
                x--;
                return {x, y};
            }
        }
    }
    else
    {
        if(start.first < end.first)
        {
            if(start.second < end.second) //up-right
            {               
                if(d >= 0)
                {
                    d += bi;
                    x++;
                }
                else
                {
                    d += ai;
                }
                y++;
                return {x, y};
            }
            else //down-right
            {
                if(d >= 0)
                {
                    d += bi;
                    x++;
                }
                else
                {
                    d += ai;
                }
                y--;
                return {x, y};
            }
        }
        else
        {
            if(start.second < end.second) //up-left
            {               
                if(d >= 0)
                {
                    d += bi;
                    x--;
                }
                else
                {
                    d += ai;
                }
                y++;
                return {x, y};
            }
            else //down-left
            {
                if(d >= 0)
                {
                    d += bi;
                    x--;
                }
                else
                {
                    d += ai;
                }
                y--;
                return {x, y};
            }
        }
    }
}

Circle::Circle(Point center, int radius)
{
    this->center = center;
    this->radius = radius;
    this->delta = 1.0 / (double)radius;
    this->theta = 0.0;
}

Point Circle::nextPoint()
{
    if(theta >= 2.0 * M_PI)
        return {center.first + radius, center.second};            
    theta += delta;
    int x = center.first + std::round((double)radius * cos(theta));
    int y = center.second + std::round((double)radius * sin(theta));
    return {x, y};
}