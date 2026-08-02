CXX = g++
CXXFLAGS = -std=c++11 -Wall -g

SOURCES = main.cpp Pipeline.cpp PostgresConnector.cpp PostgresFactory.cpp \
          RestApiConnector.cpp RestApiFactory.cpp RunCheckpoint.cpp \
          StreamingPipeline.cpp Transformation.cpp TransformationRegistry.cpp \
          BatchPipeline.cpp CheckpointManager.cpp Connector.cpp \
          ConnectorFactory.cpp CsvConnector.cpp CsvFactory.cpp


OBJECTS = $(SOURCES:.cpp=.o)

TARGET = engine

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)