# CXX = g++
# CXXFLAGS = -std=c++11 -Wall -g

# SOURCES = main.cpp Pipeline.cpp PostgresConnector.cpp PostgresFactory.cpp \
#           RestApiConnector.cpp RestApiFactory.cpp RunCheckpoint.cpp \
#           StreamingPipeline.cpp Transformation.cpp TransformationRegistry.cpp \
#           BatchPipeline.cpp CheckpointManager.cpp Connector.cpp \
#           ConnectorFactory.cpp CsvConnector.cpp CsvFactory.cpp


# OBJECTS = $(SOURCES:.cpp=.o)

# TARGET = engine

# all: $(TARGET)

# $(TARGET): $(OBJECTS)
# 	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

# %.o: %.cpp
# 	$(CXX) $(CXXFLAGS) -c $< -o $@

# clean:
# 	rm -f $(OBJECTS) $(TARGET)

engine: BatchPipeline.o CheckpointManager.o Connector.o ConnectorFactory.o CsvConnector.o CsvFactory.o Pipeline.o PostgresConnector.o PostgresFactory.o RestApiConnector.o RestApiFactory.o RunCheckpoint.o StreamingPipeline.o Transformation.o TransformationRegistry.o main.o
	g++ -std=c++11 BatchPipeline.o CheckpointManager.o Connector.o ConnectorFactory.o CsvConnector.o CsvFactory.o Pipeline.o PostgresConnector.o PostgresFactory.o RestApiConnector.o RestApiFactory.o RunCheckpoint.o StreamingPipeline.o Transformation.o TransformationRegistry.o main.o -o engine

main.o: main.cpp TransformationRegistry.h Transformation.h BatchPipeline.h PostgresFactory.h CheckpointManager.h RunCheckpoint.h
	g++ -std=c++11 -c main.cpp

BatchPipeline.o: BatchPipeline.cpp BatchPipeline.h Pipeline.h
	g++ -std=c++11 -c BatchPipeline.cpp

CheckpointManager.o: CheckpointManager.cpp CheckpointManager.h RunCheckpoint.h
	g++ -std=c++11 -c CheckpointManager.cpp

Connector.o: Connector.cpp Connector.h
	g++ -std=c++11 -c Connector.cpp

ConnectorFactory.o: ConnectorFactory.cpp ConnectorFactory.h Connector.h
	g++ -std=c++11 -c ConnectorFactory.cpp

CsvConnector.o: CsvConnector.cpp CsvConnector.h Connector.h
	g++ -std=c++11 -c CsvConnector.cpp

CsvFactory.o: CsvFactory.cpp CsvFactory.h ConnectorFactory.h Connector.h
	g++ -std=c++11 -c CsvFactory.cpp

Pipeline.o: Pipeline.cpp Pipeline.h Transformation.h ConnectorFactory.h RunCheckpoint.h
	g++ -std=c++11 -c Pipeline.cpp

PostgresConnector.o: PostgresConnector.cpp PostgresConnector.h Connector.h
	g++ -std=c++11 -c PostgresConnector.cpp

PostgresFactory.o: PostgresFactory.cpp PostgresFactory.h ConnectorFactory.h Connector.h
	g++ -std=c++11 -c PostgresFactory.cpp

RestApiConnector.o: RestApiConnector.cpp RestApiConnector.h Connector.h
	g++ -std=c++11 -c RestApiConnector.cpp

RestApiFactory.o: RestApiFactory.cpp RestApiFactory.h ConnectorFactory.h Connector.h
	g++ -std=c++11 -c RestApiFactory.cpp

RunCheckpoint.o: RunCheckpoint.cpp RunCheckpoint.h
	g++ -std=c++11 -c RunCheckpoint.cpp

StreamingPipeline.o: StreamingPipeline.cpp StreamingPipeline.h Pipeline.h
	g++ -std=c++11 -c StreamingPipeline.cpp

Transformation.o: Transformation.cpp Transformation.h
	g++ -std=c++11 -c Transformation.cpp

TransformationRegistry.o: TransformationRegistry.cpp TransformationRegistry.h Transformation.h
	g++ -std=c++11 -c TransformationRegistry.cpp