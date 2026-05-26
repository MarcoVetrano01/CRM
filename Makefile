# Compilatore e flag
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17

# Nome dell'eseguibile finale
TARGET = main

# Lista di tutti i file oggetto da generare 
OBJS = main.o clientmanager.o importer.o request.o searcher.o utils.o validator.o interface.o

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Regola per pulire la cartella dai file compilati
clean:
	rm -f $(OBJS) $(TARGET)