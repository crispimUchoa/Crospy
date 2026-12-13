# Crospy

A drag-and-drop copy-and-paste assistant built for **system tray** workflows and quick multi-folder file collection into the clipboard, developed in **C++** with **Qt 6**, **CMake**, and **Qt Creator**.

## About

The idea for **Crospy** came from a common annoyance: gathering files scattered across different folders when a website or workflow requires everything in one place or limits multi-folder uploads, without manually moving files into temporary folders.

Beyond solving a specific workflow inconvenience, the project serves as a hands-on **C++** and **Qt 6** learning project to explore how to place a list of files onto the clipboard programmatically, build dynamic grid interfaces, and work with system tray integration.

## Features (In Progress)

* **Drag-and-drop collection** to gather files into the working list (`DropBox`).
* **Dynamic card grid (`QGridLayout`)** with elided file names, tooltips showing full name and path, and image thumbnails (with fallback to standard file icons).
* **Click-to-remove cards** using an `eventFilter` with automatic grid re-indexing.
* **System tray integration** and embedded resources via `.qrc`.
* **Batch clipboard copy** to paste collected files where needed.

## Tech Stack

* **Language:** C++
* **Framework:** Qt 6 (Widgets)
* **Build System:** CMake
* **IDE:** Qt Creator

## Build and Run

```bash
git clone <repository-url>
cd Crospy
cmake -B build -S .
cmake --build build
