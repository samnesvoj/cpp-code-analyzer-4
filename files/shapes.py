import math


class Circle:
    def __init__(self, radius):
        if radius <= 0:
            raise ValueError("radius must be positive")
        self.radius = radius

    def area(self):
        return math.pi * self.radius ** 2

    def scale(self, factor, inplace=False):
        result = self if inplace else Circle(self.radius)
        result.radius *= factor
        return result


class Rectangle:
    def __init__(self, width, height):
        self.width = width
        self.height = height

    def area(self):
        return self.width * self.height

    def isSquare(self):
        return self.width == self.height


def total_area(shapes):
    total = 0
    for shape in shapes:
        total += shape.area()
    return total


def LargestShape(shapes):
    # ищем максимум вручную
    best = None
    for shape in shapes:
        if best is None or shape.area() > best.area():
            best = shape
    return best
