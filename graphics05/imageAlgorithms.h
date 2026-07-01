//#include "imageAlgorithms.cpp"

typedef std::pair<int, int> Point;

class Line
{
    Point start, end;
    int dY, dX, d, bi, ai, x, y;
public:
    Line(Point start, Point end);
    Point nextPoint();
};

class Circle
{
    Point center;
    int radius;
    double delta, theta;
public:
    Circle(Point center, int radius);
    Point nextPoint();
};