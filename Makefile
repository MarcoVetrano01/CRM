# Compilatore e flag
CXX = g++
# HO AGGIUNTO -Iinclude: NON RIMUOVERLO
CXXFLAGS = -Wall -Wextra -std=c++17 -Iinclude

# I tuoi file sorgente
SRCS = src/main.cpp src/clientmanager.cpp src/importer.cpp src/request.cpp src/searcher.cpp src/utils.cpp src/validator.cpp src/interface.cpp

# Nome dell'eseguibile finale
TARGET = main

# TRUCCO: Sostituisce automaticamente .cpp con .o nella lista SRCS.
# In questo modo OBJS conterrà "src/main.o src/clientmanager.o ..."
OBJS = $(SRCS:.cpp=.o)

# Compilazione finale dell'eseguibile
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# Regola per compilare i singoli file oggetto.
# Ora funziona perché make sa che src/main.o dipende da src/main.cpp
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Regola per pulire la cartella dai file compilati
clean:
	rm -f $(OBJS) $(TARGET)