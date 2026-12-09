#!/bin/bash

# Test script for new shell features

SHELL="/Users/lucasfujii/BasicShell/BasicShell/shell"
TMPDIR="/tmp/shell_test_$$"

mkdir -p "$TMPDIR"
cd "$TMPDIR"

echo "=== Testing New Shell Features ==="
echo

# Test 1: Conditional execution with &&
echo "Test 1: Conditional execution (&&)"
echo "echo 'First' && echo 'Second'" | $SHELL << EOF
exit
EOF
echo

# Test 2: Conditional execution with ||
echo "Test 2: Conditional execution (||)"
echo "false || echo 'Fallback command'" | $SHELL << EOF
exit
EOF
echo

# Test 3: Append redirection
echo "Test 3: Append redirection (>>)"
printf "echo 'Line 1' > output.txt\necho 'Line 2' >> output.txt\ncat output.txt\nexit\n" | $SHELL
rm -f output.txt
echo

# Test 4: Environment variable expansion
echo "Test 4: Environment variable expansion (\$VAR)"
printf "echo 'Home: \$HOME'\necho 'Shell: \$SHELL'\nexit\n" | $SHELL
echo

# Test 5: Background execution
echo "Test 5: Background execution (&)"
printf "sleep 0.5 &\necho 'Shell continues'\nexit\n" | $SHELL
echo

# Cleanup
cd /
rm -rf "$TMPDIR"

echo "=== All tests completed ==="
