# Circuit Diagram

Open `circuit_diagram.svg` in any browser or SVG viewer.

## Pin Connection Summary

### Relay Module → NodeMCU
| Relay Pin | NodeMCU Pin |
|-----------|-------------|
| VCC       | VIN (5V)    |
| GND       | GND         |
| IN1       | D1          |
| IN2       | D2          |

### DHT11 → NodeMCU
| DHT11 Pin | NodeMCU Pin |
|-----------|-------------|
| VCC       | 3.3V        |
| GND       | GND         |
| DATA      | D5          |

### LDR Voltage Divider → NodeMCU
| Component            | Connection  |
|----------------------|-------------|
| LDR (one side)       | 3.3V        |
| LDR (other side)     | A0          |
| 10kΩ Resistor (top)  | A0          |
| 10kΩ Resistor (bottom)| GND        |

### AC Appliance Connections
> ⚠️ **WARNING: Involves 230V AC mains. Only work on this if you are qualified.**

- **Light:** AC Phase → Relay COM1 → NO1 → Light live wire. Neutral directly to light.
- **Fan:** AC Phase → Relay COM2 → NO2 → Fan live wire. Neutral directly to fan.
