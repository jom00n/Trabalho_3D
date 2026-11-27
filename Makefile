CXX = g++
LIBS = -lGL -lGLU -lglut
SRCS = *.cpp source/*.cpp
EXEC = trabalhocg

all: $(EXEC)

$(EXEC):
	$(CXX) $(SRCS) -o $(EXEC) $(LIBS)

clean:
	rm -f $(EXEC) *.exe