# Project UMBRA

An Arduino escape box with physical riddles and a Node-RED dashboard.

## Concept

Project UMBRA is an interactive escape-room game for students and
puzzle enthusiasts. Players must solve three physical riddles before
the countdown ends: cover a light sensor, hold their hand at a target
distance, and enter a sequence using three buttons.

An infrared remote lets players request hints with a time penalty.
Opening the lid before completing the puzzles ends the game.

The dashboard displays the mission, live sensor readings and
statistics that help explain player precision and progress.

## Target tier

Tier 2. The features below are planned, not yet implemented.

## Planned hardware

- ELEGOO UNO R3
- Photoresistor (LDR)
- Ultrasonic distance sensor
- Three push buttons
- IR receiver module and remote control
- Three LEDs with current-limiting resistors
- Active buzzer
- Homemade lid contact
- Breadboard, resistors, jumper wires and USB cable

The IR remote and receiver are the input components not previously
used in class.

## Planned dashboard

### Mission Control
Countdown, current riddle, puzzle progress, hints and game result.

### Diagnostics & Settings
Live readings, history charts, gauges, statistics and adjustable
light and distance thresholds.

## Planned live statistics

Calculated in Node-RED:

- Moving average of the latest 20 valid distance readings.
- Cumulative time below the light threshold during a game.
- Number of exits from the target distance range.

These statistics show hand stability, darkness duration and
interrupted attempts. A reset button will clear the statistics.

## Requirements checklist

- [ ] Two different kit sensors
- [ ] At least three input components, including one new to class
- [ ] Physical outputs reacting to sensor data
- [ ] USB serial communication in both directions
- [ ] Message validation using regex and range checks
- [ ] Invalid messages rejected
- [ ] Live sensor readings, history charts and gauges
- [ ] Raw light reading (0-1023) and converted relative percentage
- [ ] Documented light conversion
- [ ] Live statistics and a statistics reset button
- [ ] Dashboard threshold alert
- [ ] Two dashboard controls that change Arduino behaviour
- [ ] Adjustable thresholds
- [ ] Two dashboard pages
- [ ] Custom HTML/CSS styling in a template node
- [ ] Structured, commented Arduino code
- [ ] Wiring diagram and at least two real setup photos
- [ ] Installation and running instructions
- [ ] Process reflection and sources
- [ ] Demo video and live demonstration

## Repository structure

- arduino/: Arduino sketches
- node-red/: exported flow and additional node list
- docs/: wiring diagram, photographs and project documentation

## Development status

Project concept and repository structure prepared.
Hardware tests and implementation are the next steps.

## Running the project

To be documented during implementation, including libraries,
serial settings, COM port and required Node-RED nodes.

## Process and reflection

To be updated during development with problems, solutions,
changes to the plan, sources and tools used.