Steps and commands to execute the program

!!!keep the execution file name as it is given in below coomands!!!

#### INPUT FILE GENERATION ####
(Generate 100 input text files for the driver.cpp)

Compilation command:-

g++ input_generator.cpp -o input_generator

Execution command:-

./input_generator.exe

Something like this will be shown:-

How many input files to generate? #### enter any number ####

#### Garage Scheduling ####
Compilation command:-

g++ garage_scheduling.cpp -o greedy

Execution command:-

./greedy.exe input_01.txt  

It will print the schedules(Static + Dynamic) along with dependency graph.


#### Comparison ####
Compilation command:-

 g++ comparison.cpp -o compare 

Just create the execution file as it will be used later.

#### Driver ####
Compilation command:-

g++ driver.cpp -o driver

Execution command:-

./driver.exe  

It will print average results over 100 input files


#### INPUT FILE FORMAT ###
1 3 4 # N=types of cars , M= mechanics, K= fatigue limit
3 1   # nodes and edges for task DAG
1 2 0.6  # T1->T2 ...probability=0.6
1    # no. of instance of a car
