# AI-Powered Filesystem Organizer

A C++ application that organizes files into categories based on the semantic similarity of their filenames. It combines text embeddings, DBSCAN clustering, and a locally hosted language model to generate descriptive folder names.

## Overview

The application follows this pipeline:

1. **Filename collection:** Collect filenames from a directory.
2. **Tokenization and embeddings:** Process filenames using the tokenizer and BGE-small-en-v1.5 embedding model.
3. **Clustering:** Use DBSCAN through mlpack to group similar filename embeddings.
4. **Folder naming:** Use a locally hosted Qwen2.5 language model to generate names for the resulting clusters.
5. **Filesystem operations:** Preview proposed file movements or move files into their assigned folders.

The system analyzes filenames only; it does not inspect file contents.

## Technologies

- **C++** — Application logic and filesystem operations
- **llama.cpp** — Local language model inference
- **Qwen2.5-3B-Instruct** — Folder-name generation
- **BGE-small-en-v1.5** — Text embeddings
- **mlpack** — DBSCAN clustering
- **Armadillo** — Matrix and vector operations
- **CMake** — Build system
- **cpp-httplib** — HTTP communication
- **nlohmann/json** — JSON handling


## Requirements

- A C++17-compatible compiler
- CMake
- The project's required dependencies, including mlpack and Armadillo
- llama.cpp with `llama-server` support
- The BGE-small-en-v1.5 embedding model at:

  `models/bge-small-en-v1.5-q4_k_m.gguf`

- An internet connection may be required the first time the Qwen model is downloaded through `llama-server`.

## Building

From the project root, configure and build the application:

cmake -S . -B build
cmake --build build


The build should produce the application executable at `build/main`, as expected by the launch script.

## Running

The recommended way to start the application is through the provided Bash script.

First, make the script executable:


chmod +x scripts/run.sh [path]

Then launch it from the project root:

./scripts/run.sh

The launch script:

1. Starts `llama-server` using the Qwen2.5-3B-Instruct model.
2. Hosts the server on `127.0.0.1:8080`.
3. Waits seven seconds for the server to initialize.
4. Starts the C++ organizer.
5. Stops the server after the organizer exits.

The script assumes `llama-server` is available on your `PATH` and that the application has already been built.


