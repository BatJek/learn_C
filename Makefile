CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
LIBS = -lglfw -lvulkan `pkg-config --cflags --libs glslang` 
# Зависимости для Dear ImGui
IMGUI_DIR = ./imgui
IMGUI_SOURCES = $(IMGUI_DIR)/imgui.cpp $(IMGUI_DIR)/imgui_demo.cpp $(IMGUI_DIR)/imgui_draw.cpp $(IMGUI_DIR)/imgui_widgets.cpp $(IMGUI_DIR)/imgui_tables.cpp
IMGUI_BACKENDS = $(IMGUI_DIR)/backends/imgui_impl_glfw.cpp $(IMGUI_DIR)/backends/imgui_impl_vulkan.cpp

# Цель для сборки
TARGET = imgui_vulkan_demo
SOURCES = imgui_vulkan_demo.cpp $(IMGUI_SOURCES) $(IMGUI_BACKENDS)

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS)

clean:
	rm -f $(TARGET)

.PHONY: all clean