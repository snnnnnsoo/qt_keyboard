#!/bin/bash

# Конфигурация сборки
BUILD_TYPE="Ninja"
BUILD_SUFFIX="ninja"
BUILD_FOLDER="build_${BUILD_SUFFIX}"
SOURCE_FOLDER="."
IMG_FOLDER="img"
IMAGE_FILE="grustnii-smail.png"

# Создаем папку для сборки
if [ ! -d "$BUILD_FOLDER" ]; then
    echo "Creating build directory: $BUILD_FOLDER"
    mkdir -p "$BUILD_FOLDER"
fi

# Переходим в папку сборки
cd "$BUILD_FOLDER" || exit 1

# Запускаем CMake
echo "Configuring with CMake..."
cmake -G "$BUILD_TYPE" "../$SOURCE_FOLDER"

# Собираем проект
echo "Building project..."
cmake --build .

# Создаем папку для изображений и копируем файл
if [ ! -d "$IMG_FOLDER" ]; then
    mkdir -p "$IMG_FOLDER"
fi

if [ -f "../$IMG_FOLDER/$IMAGE_FILE" ]; then
    echo "Copying image file..."
    cp "../$IMG_FOLDER/$IMAGE_FILE" "$IMG_FOLDER/"
else
    echo "Warning: Image file not found at ../$IMG_FOLDER/$IMAGE_FILE"
fi

# Возвращаемся в исходную директорию
cd ..

echo "Build completed successfully!"
