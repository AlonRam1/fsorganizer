AI-Powered Filesystem Organizer
================================

OVERVIEW
--------
A C++ project that organizes filenames into groups based on semantic
similarity. It uses text embeddings to represent filenames, DBSCAN to
cluster similar files, and a local language model to generate folder
names.

TECHNOLOGIES
------------
- C++
- llama.cpp for local model inference
- BGE-small-en-v1.5 for text embeddings
- mlpack for DBSCAN clustering
- Armadillo for matrix operations
- CMake for building
- cpp-httplib and nlohmann/json for HTTP and JSON handling

PROJECT STRUCTURE
-----------------
include/       Public header files
src/lib/       Library implementations
src/app/       Application entry points
test/          Integration tests
experiment/    Clustering experiments
data/          Example datasets and experiment results
models/        Embedding model

REQUIREMENTS
------------
- A C++ compiler
- CMake
- The project's required libraries and dependencies
- llama.cpp with llama-server support
- The BGE embedding model in the models/ directory

BUILDING
--------
Configure and build the project using CMake:

    cmake -S . -B build
    cmake --build build

Running the application and experiments may require additional
configuration depending on the selected target.

LOCAL LANGUAGE MODEL
--------------------
The folder-naming component uses a locally hosted language model
through an HTTP API. For example, a compatible llama.cpp server can
be started on port 8080.


