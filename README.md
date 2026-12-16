# **FileMaid**
## Overview
FileMaid is meant to make freeing up storage on your PC a lot easier. I want to ensure everyone can use this with no confusion or clunky layout.
## Set-up
### Fork the repo
bash
``git clone git@github.com:addiwagnerr/FileMaid.git``
### Install CMAKE

<u>For Windows:</u>

bash
``winget install Kitware.CMake``

<u>For macOS:</u>

bash
``brew install cmake``

### Once you have CMAKE installed, run:
bash 
``cmake -S . -B build | cmake --build build | ./build/FileMaid``

### The terminal will prompt to enter a file path from your computer

