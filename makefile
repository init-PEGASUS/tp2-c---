
CXX = g++


CXXFLAGS = -std=c++17 -Wall


SRC = main.cpp \
      Date.cpp \
      Client.cpp \
      Chambre.cpp \
      Hotel.cpp \
      Reservation.cpp


OBJ = $(SRC:.cpp=.o)


EXEC = hotel

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $(EXEC)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@


clean:
	rm -f *.o $(EXEC)
