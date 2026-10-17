#!/bin/sh
# Run the server's automated tests.
cd "$(dirname "$0")/../server" && exec python3 -m unittest discover -s tests -t tests -v "$@"
