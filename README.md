# Project UMBRA

**Juan Pascual Ferrer · Computer Toolkit · Tier 2**

## Concept

UMBRA is a three-minute escape box for students who enjoy puzzles. I turned a shoebox into a small observatory. One player covers the eye, holds a hand at the right distance and enters a sequence of symbols. Opening the lid too early ends the round. The infrared remote gives one clue per puzzle at a cost of ten seconds. The player follows the countdown and riddles on a laptop. A second page lets the game host adjust the sensors for the room and see where a player is struggling.

## The box

| [Player view](docs/box.png) | [Inside the lid](docs/inside.png) |
| --- | --- |
| <img src="docs/box.png" height="320" alt="The Watcher, The Threshold and The Message on the closed lid"> | <img src="docs/inside.png" height="320" alt="Open box with the Uno, breadboard, sensor wiring and foil lid contacts"> |

[Open the wiring diagram](docs/wiring.svg) to see how the sensors, buttons and lid contact connect to the Uno. The built-in LED on D13 lights up when the player wins. The three green LEDs on the lid are not wired into the game.

## How to run it

Use [ProjectUmbra.ino](arduino/ProjectUmbra/ProjectUmbra.ino) for the full game. The other Arduino folders contain earlier tests.

1. Connect the Uno R3 by USB. In Arduino IDE, install **IRremote 4.x** by Armin Joachimsmeyer. Open the game sketch and select **Arduino Uno** and the board's port. I used **COM6**.
2. Stop Node-RED before uploading the sketch. After uploading, close the Arduino Serial Monitor and Serial Plotter so Node-RED can use the port.
3. With Node.js and Node-RED installed, start Node-RED and open **Manage palette → Install** in the [editor](http://localhost:1880/). Install `node-red-node-serialport` and `@flowfuse/node-red-dashboard` if missing. The [node list](node-red/nodes.md) includes the versions and serial message format.
4. Stop the running server with **Ctrl+C**. With Node-RED Projects disabled, open PowerShell in the repository root and start the [saved flow](node-red/flows.json).

   ```powershell
   node-red.cmd (Resolve-Path .\node-red\flows.json).Path
   ```

5. Both serial nodes use **9600 baud, 8N1** and newline-separated messages. For a different port, open the [editor](http://localhost:1880/), edit **UMBRA USB** inside **Arduino input** and click **Deploy**.
6. In [Diagnostics & Settings](http://localhost:1880/umbra/analysis), read the raw light value with the eye covered and uncovered. Choose a limit between the two readings. The defaults are 90 for light and 12 cm for distance. Click **Apply to Arduino** and check **Current Arduino settings** for the values returned by the board.
7. Close the lid and click **Start mission** in [Mission Control](http://localhost:1880/umbra/mission). Use **Reset game** to return to standby.

<details>
<summary>How to test all three puzzles</summary>

Cover the eye for three seconds. Hold your palm in front of the two ultrasonic transducers at the selected distance until the next riddle appears. Press and release Sun, Moon, Star, Sun. The screen should show **Mission complete** and the onboard LED should light up. In a separate round, try opening the lid early.

</details>

## Live statistics

The Uno sends a line about every 250 ms. Node-RED checks the format with a regular expression and rejects values outside the allowed ranges. It shows the raw 10-bit light reading beside its relative percentage, calculated as `raw × 100 / 1023`. For example, 129 becomes 12.6%. The light card changes colour below the selected limit.

| Statistic | What it tells the operator |
| --- | --- |
| Minimum and maximum light | These show how much the light changes when the eye is covered. They help set a limit that works in the current room. |
| Moving average of up to 20 valid distances | Small movements make the current distance jump. The average helps show whether the hand is generally too close or too far away. |
| Target entries | Node-RED counts an entry when the hand moves from outside to within 2 cm of the target. At 12 cm, the zone is 10–14 cm. Repeated entries suggest that the player is correcting their position. |

The first valid distance after a reset or target change sets the starting position. The statistics use a narrow zone of ±2 cm to measure precision. For the puzzle itself, Arduino allows ±4 cm and looks for 15 good samples. Three consecutive misses interrupt the hold. A distance of `-1` shows **No echo** and is excluded from the average and chart. The gauge keeps its last valid reading.

**Reset statistics** starts a fresh session on the next reading. It leaves the game and the five-minute charts running. **Reset game** only resets the game.

## Tier 2 checklist

- [x] Two measuring sensors from the kit, the LDR and the HC-SR04, plus the buttons, lid contact and IR remote. We had not used the remote in class.
- [x] Physical feedback from the onboard LED after solving the puzzles.
- [x] Commented Arduino functions and two-way USB serial communication with message validation.
- [x] Live gauges, history charts, raw and converted light values and a threshold alert.
- [x] Start and reset controls, adjustable light limit and distance target.
- [x] Moving average, target entry counter, light minimum and maximum, and a statistics reset.
- [x] Two dashboard pages with custom HTML and CSS in FlowFuse templates.

## Process & reflection

I planned to test each part separately, put everything in the box and then build the dashboard. I started with the light sensor and the ultrasonic sensor. Both worked on the desk. After fitting the parts to the lid, I had to go back to testing individual connections.

The biggest problem was the distance sensor. It gave me two or three readings and then kept sending `DISTANCE,INVALID`. I first thought it was a power problem. I checked the Serial Monitor and saw the same error there, which showed me that the problem came before Node-RED. I found loose connections, reconnected the wires and started getting readings again.

I had a different problem when the gauges worked but the graphs were empty. The final flow gives light and distance their own topics so the charts can identify each series. This helped me understand why checking the message at each step is useful.

Next time I would label the wires before mounting the sensors and leave enough slack to open the box without pulling on the connections. I would also save a few sample messages to test the dashboard without having to move my hand over the box each time.

### Sources and tools

I used the Computer Toolkit assignment, the ELEGOO Uno R3 kit, Arduino IDE and its Serial Monitor, Node-RED, Git and GitHub. I used ChatGPT to help with code, debugging, the wiring diagram and the English documentation.

- [Arduino-IRremote](https://github.com/Arduino-IRremote/Arduino-IRremote)
- [Node-RED Function nodes](https://nodered.org/docs/user-guide/writing-functions)
- [FlowFuse charts](https://dashboard.flowfuse.com/nodes/widgets/ui-chart.html) and [templates](https://dashboard.flowfuse.com/nodes/widgets/ui-template.html)
