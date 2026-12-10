from vpython import *
from PySide6.QtWidgets import *

def loadOBJ():
    obj_path = getOBJpath()
    convertOBJ(obj_path)

def convertOBJ(obj_path: str):
    dfsfd = 1

def getOBJpath():
    file_path, _ = QFileDialog.getOpenFileName(
        None,
        "Select an OBJ file",
        "",
        "OBJ Files (*.obj)"
    )

    if not file_path:
        return None

    return file_path