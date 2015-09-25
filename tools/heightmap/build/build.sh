#!/bin/bash

gcc ../../../common/src/System/Unix/IOHelper.c  ../../../common/src/System/Error.c ../../../common/src/Graphics/TextureHelper.c ../../../common/src/Graphics/TextureLoader.c ../src/main.c -o ../bin/heightmap -I ../../../common/src/ -I ../src/ -lm
