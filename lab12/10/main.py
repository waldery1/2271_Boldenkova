import math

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

class Segment:
    def __init__(self, p1, p2):
        self.p1 = p1
        self.p2 = p2

    def __str__(self):
        return "Segment: " + str(self.p1) + " - " + str(self.p2)

    def length(self):
        return math.sqrt((self.p2.x - self.p1.x) ** 2 + (self.p2.y - self.p1.y) ** 2)

s = Segment(Point(0, 0), Point(3, 4))
print(s)
print(s.length())

obj = Rectangle(Point(0, 0), Point(3, 4))
print(obj)

obj.__class__ = Segment
print(obj)
print(obj.length())
