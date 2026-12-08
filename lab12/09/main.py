class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def __str__(self):
        return "(" + str(self.x) + ", " + str(self.y) + ")"

class Rectangle:
    def __init__(self, p1, p2):
        self.p1 = p1
        self.p2 = p2

    def __str__(self):
        return "Rectangle: " + str(self.p1) + " - " + str(self.p2)

def rect_area(self):
    w = abs(self.p2.x - self.p1.x)
    h = abs(self.p1.y - self.p2.y)
    return w * h

Rectangle.area = rect_area

r = Rectangle(Point(1, 5), Point(6, 2))
print(r.area())
