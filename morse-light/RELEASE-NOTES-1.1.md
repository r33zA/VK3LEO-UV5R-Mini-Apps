# MORSE LIGHT v1.1

## Changes

- Added MIT OPEN SOURCE to the About screen.
- Verified compatibility with firmware v1.0.27.
- Verified saved messages and settings survive an application update.
- Restored MORSE LIGHT as the Web Apps Manager display title.
- Removed the prominent application-card warning.
- Added the official repository installation button.
- Updated installation instructions and documentation.

## Validation

- Strict host regression suite: PASS.
- Firmware upgrade retention: PASS.
- Application update from v1.0 to v1.1: PASS.
- All five saved messages retained.
- All three non-default settings retained.
- Subsequent power-cycle retention: PASS.
- Final functional hardware checks: 5/5 PASS.

Tested on UV-5R Mini NRFB V0.05 / HW V1.7
with Open-UV5R-Mini firmware v1.0.27.

The Morse engine, application identity, storage key and
record format remain unchanged.

Minimum firmware remains 1.0.26.

## Installation

See the [repository homepage](../README.md#quick-install)
and [illustrated user guide](USER-GUIDE.md).

## Compatibility and limitations

See the [repository compatibility information](../README.md#morse-light).

Third-party application artwork remains unsupported by the
Web Apps Manager. Physical optical timing and RAM/stack
usage remain unmeasured. Other hardware variants have not
been independently validated.

SOS is reserved for genuine distress.

## Acknowledgements

Thanks to MegaTheLEGEND and the Open-UV5R-Mini contributors,
particularly for implementing application storage preservation.

73 de VK3LEO
