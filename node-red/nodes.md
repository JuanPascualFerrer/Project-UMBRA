# Project UMBRA · Node-RED

## Extra nodes

Install these packages from **Menu → Manage palette → Install** if they are missing.

| Package | Version used | Purpose |
| --- | --- | --- |
| `node-red-node-serialport` | 2.1.0 | Send and receive data over USB |
| `@flowfuse/node-red-dashboard` | 1.39.0 | Pages, templates, gauges and charts |

The Function nodes use JavaScript. No other packages are needed for the flow.

## Run the dashboard

1. Connect the Uno with `ProjectUmbra.ino` uploaded. Close the Arduino Serial Monitor and Plotter.
2. Stop any running Node-RED instance with **Ctrl+C**. Open PowerShell in the repository root and run the command below with Node-RED Projects disabled.

```powershell
node-red.cmd (Resolve-Path .\node-red\flows.json).Path
```

3. The serial nodes share **COM6** at **9600 baud, 8N1**. If the port is different, open the [editor](http://localhost:1880), edit **UMBRA USB** in **Arduino input** and click **Deploy**.
4. Open [Mission Control](http://localhost:1880/umbra/mission) to start or reset the game. Close the lid before starting. The Arduino checks the puzzles and runs the timer.
5. Open [Diagnostics & Settings](http://localhost:1880/umbra/analysis) to check the sensors. Set the light limit between the covered and uncovered raw readings. Choose a distance target and click **Apply to Arduino**. Check that the values under **Current Arduino settings** change.

## Live statistics

- **Light** is the raw reading × 100 / 1023, rounded to one decimal place. The card turns orange below the light limit. The minimum and maximum help choose a limit for the room.
- **Average distance** uses up to 20 recent valid readings. It smooths small hand movements. A missing echo skips the graph and average. The gauge keeps its last valid value.
- **Target entries** counts moves from outside to within 2 cm of the target. Repeated entries can show that the player is struggling to hold still. The first valid reading after a reset or target change sets the starting position.
- **Reset statistics** starts a new session on the next reading. It leaves the game and five-minute charts running. **Reset game** returns the Arduino to standby.

## USB messages

The Arduino sends a line about every 250 ms. **Check USB data** checks the format and the range of each number. Distance is in millimetres. A value of `-1` means no echo.

```text
DATA,raw,mm,stage,seconds,step,lidOpen,lightLimit,targetCm,hints,hintVisible,mistakes,holding
DATA,129,355,2,150,0,0,90,12,0,0,1,0
```

This example gives 12.6% light and 35.5 cm. The dashboard sends `START`, `RESET`, `L90` or `D12`, one command per line. The light limit accepts 1–1023 and the distance target accepts 5–40 cm.
