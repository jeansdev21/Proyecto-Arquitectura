# Nombre del ejecutable
TARGET = simulador_cache

# Compilador y banderas
CXX = g++
CXXFLAGS = -std=c++11 -Wall

# Regla principal: Compila y genera el ejecutable
all: $(TARGET)

$(TARGET): main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o $(TARGET)

# Regla para limpiar los archivos generados
clean:
	rm -f $(TARGET)

# Regla para ejecutar directamente
run: all
	./$(TARGET)