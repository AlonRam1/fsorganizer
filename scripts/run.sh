#!/bin/bash

echo "Starting LLM server...\n"

llama-server -hf Qwen/Qwen2.5-3B-Instruct-GGUF:Q4_K_M   --host 127.0.0.1 --port 8080 &

SERVER_PID=$!

sleep 7

echo "Starting organizer...\n\n"

./build/main "$@"

kill "$SERVER_PID"
