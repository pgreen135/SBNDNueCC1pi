#!/bin/bash

# Get the name of the OS release (used to distinguish between SL7 and EL9)
MY_OS_REL=$(cat /etc/os-release | grep ^NAME | sed -e 's/NAME=//g' -e 's/"//g')

# Finds the directory where this script is located. This method isn't
# foolproof. See https://stackoverflow.com/a/246128/4081973 if you need
# something more robust for edge cases (e.g., you're calling the script using
# symlinks).
THIS_DIRECTORY="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"

export NUE_ANALYZER_DIR=${THIS_DIRECTORY}
export PATH=${PATH}:${NUE_ANALYZER_DIR}/bin

# Set the library path for loading the XSecAnalyzer shared library at runtime
if [ "$(uname)" = "Darwin" ]; then
  # macOS platform
  export DYLD_LIBRARY_PATH=${DYLD_LIBRARY_PATH}:${THIS_DIRECTORY}/lib
else
  # Assume a GNU/Linux platform
  export LD_LIBRARY_PATH=${LD_LIBRARY_PATH}:${THIS_DIRECTORY}/lib
fi