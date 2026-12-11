# import Buttons
import time
from vpython import *
from RenderWindow import *
from Buttons import createAllButtons

vPythonCanvas: canvas = None

def buildRenderer(_canvas: canvas):
    _canvas = canvas(width=600, height=300, background=color.black)
    sphere(radius=1, color=color.green)

    while True:
        time.sleep(1)

if __name__ == "__main__":
    # створення qt вікна, яке містить наш рендер
    windowClass = RenderWindowClass(_canvas = vPythonCanvas)
    window = windowClass.initWindow(startVPythonFunc = buildRenderer(_canvas = vPythonCanvas))
    # додавання кнопок
    createAllButtons(window)
    # початок роботи програми
    windowClass.startApp()