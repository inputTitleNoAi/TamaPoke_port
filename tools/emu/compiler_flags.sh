# Shared by the emulator and the headless test runner.
# Recent Apple Command Line Tools may ship libc++ only inside the SDK.
sdk_flags=()
if [[ "$(uname -s)" == Darwin ]]; then
  headers="$(xcrun --show-sdk-path)/usr/include/c++/v1"
  if [[ -f "$headers/cstdint" ]]; then
    sdk_flags=(-nostdinc++ -isystem "$headers")
  fi
fi
