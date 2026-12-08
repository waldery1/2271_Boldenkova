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

r = Rectangle(Point(1, 5), Point(6, 2))
print(r)
