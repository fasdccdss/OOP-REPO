# from vpython import *
import ObjLoader
from PySide6.QtWidgets import QPushButton, QToolBar

def createAllButtons(window):
    addObjButton(window)

def addObjButton(window):
    toolbar = QToolBar("Tools")
    window.addToolBar(toolbar)
    
    LoadOBJbutton = QPushButton("Click me")
    LoadOBJbutton.clicked.connect(ObjLoader.loadOBJ)

    toolbar.addWidget(LoadOBJbutton)
    # Show the button
    # LoadOBJbutton.show()