## How to build and run (on Linux)
Build with `make`  
Run with `./warehouse`  
Clear build files with `make clean`
## Structure
Language - C++ (std 20)  
Multithreading - POSIX API

### Warehouse
Class that defines operations on warehouse capacity and docks
### Truck
Class that calls atomic warehouse functions to operate on capacity and occupy/release docks

## How to use
The following prompt will appear when running with `./warehouse`
```
N:
M:
K:
```
Enter the values  
`N` - number of docks  
`M` - number of threads and trucks (truck per thread)  
`K` - number of jobs each thread (truck) has to do  

Get results with debug output.