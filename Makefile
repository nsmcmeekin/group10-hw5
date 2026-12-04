all: hw5_group10

run: hw5_group10
  ./hw5_group10

hw5_group10: main.o
  g++ -o hw5_group10 main.o

main.o: main.cpp
  g++ -c main.cpp -o main.o

clean:
  rm -f main.o hw5_group10
