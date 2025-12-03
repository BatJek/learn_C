# Простая программа с Dear ImGui и Vulkan

Это простой пример программы на C++ с использованием Dear ImGui и Vulkan с комментариями на русском языке.

## Требования

- Установленный Vulkan SDK
- Установленная библиотека GLFW (`sudo apt install libglfw3-dev` для Ubuntu/Debian)
- Установленный компилятор C++ с поддержкой C++17

## Установка и запуск

1. Установите зависимости:
   ```bash
   # Для Ubuntu/Debian
   sudo apt install libglfw3-dev vulkan-sdk
   ```

2. Скачайте исходный код Dear ImGui:
   ```bash
   git clone https://github.com/ocornut/imgui.git
   ```

3. Соберите проект:
   ```bash
   make
   ```

4. Запустите программу:
   ```bash
   ./imgui_vulkan_demo
   ```

## Описание

Программа создает окно с интерфейсом Dear ImGui, используя Vulkan в качестве графического API. Пример демонстрирует:

- Инициализацию Vulkan
- Создание окна с помощью GLFW
- Настройку Dear ImGui для работы с Vulkan
- Отображение простого интерфейса с кнопками

Все комментарии в коде на русском языке для лучшего понимания.