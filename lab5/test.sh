#!/bin/bash

# Configuration
SERVER_EXEC="./echo_server"            # Path to the server executable
CLIENT_EXEC="./echo_client"       # Path to your echo_client executable
SERVER_PORT=8080                  # Server listening port (must match server.c)
TEST_MESSAGE="Hello, Echo Server!" # Message to send via client
SERVER_LOG="server.log"           # File to store server output
CLIENT_OUTPUT_LOG="client.log"    # File to store client output

echo "--- Starting Automated Test ---"

# 1. Ensure server executable exists
if [ ! -f "$SERVER_EXEC" ]; then
    echo "Error: Server executable '$SERVER_EXEC' not found."
    echo "Please run 'make all' first to compile the server."
    exit 1
fi

# 2. Ensure client executable exists
if [ ! -f "$CLIENT_EXEC" ]; then
    echo "Error: Client executable '$CLIENT_EXEC' not found."
    echo "Please make sure it's in the same directory or provide its full path."
    exit 1
fi

# 3. Clean previous log files
echo "Cleaning previous log files..."
rm -f "$SERVER_LOG" "$CLIENT_OUTPUT_LOG"

# 4. Start the server in the background
echo "Starting server '$SERVER_EXEC' on port $SERVER_PORT in background..."
# nohup ensures the server keeps running even if the script detaches
# Redirecting stdout and stderr to SERVER_LOG
nohup "$SERVER_EXEC" > "$SERVER_LOG" 2>&1 &
SERVER_PID=$! # Capture the PID of the background server process
echo "Server started with PID: $SERVER_PID"

# 5. Give the server a moment to start up and bind to the port
sleep 1

# Check if the server process is actually running
if ! ps -p "$SERVER_PID" > /dev/null; then
    echo "Error: Server process (PID $SERVER_PID) did not start successfully."
    echo "--- Server Log ---"
    cat "$SERVER_LOG"
    echo "------------------"
    exit 1
fi
echo "Server is running."

# 6. Run the client with the test message
echo "Running client '$CLIENT_EXEC' with message: \"$TEST_MESSAGE\""
"$CLIENT_EXEC" "$TEST_MESSAGE" > "$CLIENT_OUTPUT_LOG" 2>&1
CLIENT_EXIT_CODE=$? # Capture client's exit code

# 7. Check client's exit status
if [ "$CLIENT_EXIT_CODE" -eq 0 ]; then
    echo "Client exited successfully (exit code 0)."
else
    echo "Error: Client exited with non-zero code $CLIENT_EXIT_CODE."
    echo "--- Client Output ---"
    cat "$CLIENT_OUTPUT_LOG"
    echo "---------------------"
fi

# 8. Stop the server
echo "Attempting to stop server (PID: $SERVER_PID)..."
kill "$SERVER_PID" # Send SIGTERM to the server process
wait "$SERVER_PID" 2>/dev/null # Wait for the server process to terminate, suppress "No such process" if it's already gone
if [ $? -eq 0 ]; then
    echo "Server stopped successfully."
else
    echo "Server process may not have terminated gracefully or was already stopped."
fi

echo "--- Test Summary ---"
echo "Server log content:"
cat "$SERVER_LOG"
echo "--- Client Output (if any) ---"
cat "$CLIENT_OUTPUT_LOG"
echo "--------------------"

if [ "$CLIENT_EXIT_CODE" -eq 0 ]; then
    echo "TEST RESULT: PASSED"
    exit 0
else
    echo "TEST RESULT: FAILED"
    exit 1
fi
