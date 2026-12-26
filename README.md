# Asset Tracker

A small solar box that you bolt to a trailer, a tool store or a generator, and that you can print and build yourself. It tells you **where the thing stands, and when somebody starts to move it.** It finds its position by satellite and sends it by LoRa to a [receiver](https://github.com/boodskap/lora-receiver) or to a LoRaWAN gateway. The receiver can pass it on to [Boodskap](https://boodskap.io), an IoT platform. There is no SIM card and no monthly fee.

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes. Companies are welcome to take it further: see [To make this a product](#to-make-this-a-product).
>
> Have someone qualified check the fitting before you use it.

**Who it is for:** builders and equipment hire, farms, events, facility teams, workshops, utilities and depots that lend out trailers, lockable tool stores, lighting towers, pumps, compressors and generators.

> [!WARNING]
> **What it must not be used for**
> - **Following people.** It is for things. Tell everybody who drives, tows or uses the thing that a tracker is on it, what it records and who can see it. Never fit it in secret. That can be a crime.
> - **Things that belong to someone else,** unless the owner agrees.
> - **Protecting people or machines.** Reports take minutes and can get lost. Never use it for machine protection, an emergency stop, or in place of a certified alarm.
> - **Explosive areas.** Never fit it where fuel vapour, gas or dust could form an explosive mix. On a generator that includes the fuel filler, the tank and its vent, and a closed housing with fuel or a starter battery inside.

> [!IMPORTANT]
> **It is heard only inside the range of your own receiver or of a LoRaWAN gateway.** Once a stolen trailer is out of range, you see only the last place it was heard from. For things that travel across the country, you need many gateways or a tracker with a SIM card.

## What it does

- **Speaks up when it is moved.** After a few seconds of handling it reports `disturbed` at once. The first position follows about three minutes later, and then one about every ten minutes on the way.
- **Tells you where it stopped,** three minutes after it came to rest.
- **Knows a running engine from a journey.** Shaking alone does not count as moving: two positions have to lie more than 100 m apart. A generator that shakes on the spot is looked up only once an hour.
- **Says how old its position is,** so an old one is never mistaken for a new one.
- **Says once an hour that it is still there.**
- **Runs on sunlight.** A small panel on top charges a 500 mAh battery inside, which should last about five weeks without any sun.
- **Two ways to send.** The [LoRa Receiver](https://github.com/boodskap/lora-receiver) or a LoRaWAN gateway. You can switch later without opening the case.

```mermaid
flowchart LR
  S[Satellites] --> A[Asset tracker]
  A -- LoRa --> R[Receiver]
  A -. or LoRaWAN .-> G[Gateway and network server]
  R --> D[Display and web page]
  R -- Wi-Fi --> B[Boodskap]
  G --> B
```

## Contents

[How it fits together](#how-it-fits-together) · [How far it reaches](#how-far-it-reaches) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly) · [Fitting it](#fitting-it) · [Using it](#using-it) · [How it decides](#how-it-decides) · [LoRaWAN](#using-a-lorawan-gateway) · [Battery](#battery-life) · [Limits](#limits-and-cautions) · [Packaging](#packaging) · [To make this a product](#to-make-this-a-product)

## How it fits together

![Cutaway of the asset tracker bolted to a steel plate, with every part named](docs/images/cutaway.png)

![Exploded view of the asset tracker with every part named](docs/images/exploded.png)

The satellite antenna has its own small housing beside the solar panel, because a panel above it would block the sky. The LoRa antenna stands aslant at the same end, away from the panel and the battery. The bolts go through steel sleeves, so the plastic cannot creep and let them come loose. Two rubber pads lift the case off hot steel.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

The pictures are drawn from the 3D model. They show the [circuit board](#circuit-board); a hand-wired unit has the two radio boards stacked instead. Nuts, small screws and wires are left out, and small details on the bought parts are simplified.

## How far it reaches

- Nobody has measured the range of this unit. Buildings, hills, other machines and wet trees shorten it. **Steel close to the antenna shortens it a lot.** So fit the tracker at an edge, with as little steel as possible beside and above it.
- Put the receiver high up near a window, or outdoors under a roof. Learn where your site's edges are with the [range tester](https://github.com/boodskap/range-tester), or by driving round with the tracker.
- **Leaving the site can look like silence.** The last thing you hear is often `disturbed` or a first position. Take a silent tracker as seriously as a moving one.
- LoRaWAN gateways of your own, of your town or of a public network can cover more. Look up their coverage first.
- A satellite position is good to a few metres in the open, and to tens of metres between tall buildings. Under a metal roof or in a hall there is usually none.

## Parts and cost

About **₹4,900** for one, before delivery. Prices were seen in December 2026, so check them before you order. Those marked "est." are our estimates. The [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) costs about ₹3,100 and serves many sensors.

| Part | Qty | About ₹ |
|---|---|---|
| **Electronics** | | **4,370** |
| Seeed XIAO nRF52840 **Sense** ([DigiKey India](https://www.digikey.in/en/products/detail/seeed-technology-co-ltd/102010469/16652896)) | 1 | 1,490 |
| Seeed L76K GNSS module for XIAO, with its antenna (109100021, [Evelta](https://evelta.com/l76k-gnss-module-for-xiao-seeed-studio/); price seen at DigiKey India) | 1 | 1,810 |
| Seeed Wio-SX1262 for XIAO, LoRa radio ([Evelta](https://evelta.com/wio-sx1262-lora-module-for-xiao-seeed-studio)) | 1 | 617 |
| LiPo cell 503035, 3.7 V 500 mAh, with protection board (price of a similar cell) | 1 | 299 |
| JST plug and socket with wires, 2-pin ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 1 | 39 |
| Solar panel, 5 V 60 mA, 68 × 37 mm ([iFuture](https://ifuturetech.org/product/0-3w-5v-60ma-solar-panel-with-wire/)) | 1 | 75 |
| KSD9700 heat switch, 40 °C, normally closed ([iFuture](https://ifuturetech.org/product/ksd9700-250v-5a-plastic-thermostatic-temperature-switch-nc-40-c/)) | 1 | 25 |
| 1N5819 Schottky diode ([Quartz Components](https://quartzcomponents.com/products/1n5819-shottky-barrier-diode)) | 1 | 3 |
| 1N4733A zener diode, 5.1 V 1 W ([pack of 5](https://www.electroncomponents.com/5V1-Zener-Diode-1W-IN4733)) | 1 | 15 |
| **Case and fixing** | | **530 (est.)** |
| M6 × 40 mm hex bolts, stainless A2-70, with 8 washers (18 mm, 1.6 mm thick) and 4 lock nuts | 4 | 80 |
| Steel sleeves, 10 mm outside, 6.4 mm inside, **20.0 mm long, all four the same** | 4 | 100 |
| ASA filament, about 180 g, and TPU 95A filament, about 20 g | | 250 |
| Small screws as below, neutral-cure silicone, foam tape and soft foam that do not conduct, insulating tape, thin wire, heat-shrink | | 100 |

- **It must be the Sense version.** The plain XIAO nRF52840 cannot feel movement.
- **The L76K was out of stock at DigiKey India when we looked,** with a delivery time of 40 weeks. We could not confirm Evelta's stock. Get this part before you buy the rest.
- Check that a thin LoRa antenna for 865 MHz comes with the radio board. If not, add about ₹150 (est.).
- The circuit board is optional and not in these prices.

**Screws**, all stainless steel:

| Screw | Qty | For |
|---|---|---|
| **M2.5 × 14 mm** pan head | 3 | Tray to base. Do not use 10 mm here: they barely grip, and the boards could shift onto the battery |
| M2.5 × 10 mm pan head | 6 | Hood |
| M2.5 × 12 mm countersunk, with plain nuts | 4 | Sunshade to hood |
| M2.5 × 8 mm pan head | 4 | Antenna pod to hood, from inside. Longer ones can reach the antenna |

## Printing

The STL files in [`hardware/stl`](hardware/stl) are already turned the right way up, and by our check none needs supports. The two 3MF files hold whole plates, [one in ASA](hardware/plates-plate-1-asa.3mf) and [one in TPU](hardware/plates-plate-2-tpu.3mf). [The STEP file](hardware/asset_tracker.step) is there for changes in CAD, and [`hardware/source`](hardware/source) has the design in text form.

| File | Copies | Material | Walls, infill |
|---|---|---|---|
| `base` | 1 | ASA | **6, 100%** |
| `hood` | 1 | ASA | **4, 100%** |
| `antenna_pod` | 1 | ASA | 4, 40% |
| `sunshade` | 1 | ASA | 4, 30% |
| `tray` | 1 | ASA | 3, 40% |
| `spacer_print_4`, `wire_sleeve` | 4 and 1 | ASA | solid |
| `rubber_pad_print_2` | 2 | **TPU 95A** | 4, 100% |

Use a 0.4 mm nozzle and 0.2 mm layers. Print the ASA parts in a closed printer with fresh air in the room. **Do not use PLA or PETG,** and do not use less infill for the base and the hood: our first versions with less missed our strength goal. Pull hard on the finished base's ears by hand, and do not use one whose layers come apart.

The base and the hood are longer than the ones of our other solar sensors, so do not mix them.

## Wiring

There are two ways to build it: wire it by hand as shown here, or use the [circuit board](#circuit-board). The diagram is also in [a PDF](docs/wiring_diagram.pdf) for printing.

![Wiring diagram with every part named](docs/images/wiring.png)

### First cut the D0 pin

Do this **before you join the XIAO and the radio board**. By Seeed's board files, the radio board has a 10 kΩ resistor from D0 to 3V3. It would waste about 8 mAh a day.

1. Hold the XIAO with its USB socket at the top. D0 is the first pin on the left. Cut that one pin flush with its black strip, so that it cannot enter the radio board. If the strip is not soldered yet, pull that pin out of it instead.
2. Solder the battery socket's lead to the BAT pads under the XIAO, because the radio board will cover them. Solder the wire for WUP to D0 on the XIAO itself.
3. Join the two boards. With no battery, no USB and nothing on the other end of the D0 wire, measure between D0 and 3V3. **The meter must not show about 10 kΩ.** If it does, the pin still touches.

### Connections

| From | To |
|---|---|
| Panel + | Heat switch, first leg |
| Heat switch, second leg | 1N5819, plain end |
| Heat switch, second leg | 1N4733A zener, striped end |
| 1N5819, striped end | XIAO 5V |
| 1N4733A zener, plain end | GND |
| Panel − | GND |
| Battery +, through the plug | XIAO BAT+ pad |
| Battery −, through the plug | XIAO BAT− pad |
| XIAO 3V3 | L76K 3V3 |
| XIAO GND | L76K GND |
| XIAO D6 | L76K RX |
| XIAO D7 | L76K TX |
| XIAO D0, **with its pin cut** | L76K WUP |
| LoRa antenna | The small round socket on the Wio-SX1262 |
| Satellite antenna | The small round socket on the L76K |

Solder the five wires straight to the L76K, without pin rows. **Follow the names printed on it:** we could not open Seeed's page to confirm where each pin sits. Leave its 5V and RST free. The radio board uses D1 to D5 and D8 to D10, so leave those free too.

## Circuit board

The pictures of the board are [further up, beside the other pictures of the product](#how-it-fits-together).

The board replaces the wiring above, except the five wires to the satellite receiver, which lies beside it. The radio boards are the same bought ones, and the program does not change. The pictures of the radio boards are simplified.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it. This is version 0.1.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/asset_tracker_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**What is different from the hand wiring**

- The D0 pin does not have to be cut, because D0 is not joined to the LoRa board here.
- A transistor (AO3401A) is meant to keep a reversed battery away from the XIAO. Still check the polarity with a meter.
- The battery, panel and heat switch have plugs of their own size or number of pins.

**Files**, all in [`hardware/pcb`](hardware/pcb):

| File | For |
|---|---|
| `asset_tracker.kicad_pro`, `.kicad_sch`, `.kicad_pcb` | Editing in KiCad 9 |
| [`fabrication/asset_tracker_gerbers.zip`](hardware/pcb/fabrication/asset_tracker_gerbers.zip) | The board maker |
| [`asset_tracker_parts_list.csv`](hardware/pcb/fabrication/asset_tracker_parts_list.csv), [`asset_tracker_placement.csv`](hardware/pcb/fabrication/asset_tracker_placement.csv) | Assembly. Whoever orders fills in the shop's part numbers and looks at each part's direction in the maker's preview |
| [`asset_tracker_schematic.pdf`](hardware/pcb/fabrication/asset_tracker_schematic.pdf), [`asset_tracker_assembly_drawing.pdf`](hardware/pcb/fabrication/asset_tracker_assembly_drawing.pdf) | Reviewing and building |
| `asset_tracker.step` | The board in 3D |
| `board.py`, `fit.json` | How the board was made and checked against the case |

**To order:** 2 layers, 1.6 mm thick, lead-free finish. The maker can fit the small parts. The plugs and the two radio boards are soldered by hand.

**Plugs:**

| Plug | Type | For |
|---|---|---|
| J1 BATTERY | JST PH, 2 pins | The battery. Its + and − are printed beside it |
| J2 SOLAR | JST XH, 2 pins | The panel |
| J3 HEAT SW | JST XH, 3 pins | The heat switch, on the two outer pins |
| J4 L76K | 5 holes | Five short wires to the satellite receiver, name to name: **3V3, G, RX, TX, WUP**. Solder the wires in: a pin row is not needed |

**Putting it together**

1. Solder the small parts, or have the board maker do it, then the three sockets and the five wires.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Plus and minus are marked on the XIAO and on the board. Put the XIAO on with the wires through the two inner holes. Check that they touch nothing else, solder the 14 pins and then the two wires, and cut them to 2 mm or less.
3. Solder two 1 × 7 pin rows for the LoRa board, and plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit both antennas.
4. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. Power it by USB first, without the battery, and load the program. Then unplug the USB, check the battery's polarity with a meter, and plug the battery in.

**In the case:** use no screws for the board, because the battery is right below. Use tape and a foam pad.

1. **Cut every pin under the board to 2 mm or less.** Put insulating tape over the heads of the tray's three steel screws. Two of them lie right under the board, and a long pin that touches one could cause a short.
2. Lay the board on the tray on 2.5 mm thick foam tape that does not conduct, and the L76K beside it on the same tape. Nothing of the L76K may touch the board.
3. Stick a pad of soft foam that does not conduct, about 10 × 12 mm and 7 mm thick, on the flat top of the LoRa board, between the two rows of pin tips and at the end away from the button. In our 3D model the gap from there to the hood's roof is 5.7 mm. Measure yours, and take foam that is 1 to 1.5 mm thicker than your gap. Do the same on the L76K.
4. Close the hood. It should touch the pads lightly. If you have to press it to close it, a pad is too thick.

**Not confirmed from a maker's drawing:** the height of the LoRa board's sockets (we took 8.5 mm) and the thickness of the radio boards (1.2 mm). Compare them with your parts before you order.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **On a hand-wired unit, cut the [D0 pin](#first-cut-the-d0-pin) before you join the boards. Always fit both antennas before you give it power.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/asset_tracker`, choose **Seeed XIAO nRF52840 Sense**, and upload. If the port does not appear, press the reset button twice quickly. Do that too when the solar panel is plugged in: to save power the tracker turns its USB part off in the sun, and looks for a computer only every ten minutes. Or unplug the panel first.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your tracker. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

A green light on the XIAO blinks once when it starts. Five red blinks mean that the radio was not found.

## Assembly

On a hand-wired unit, first [cut the D0 pin](#first-cut-the-d0-pin). Load the firmware and try everything on the table. **Finish all soldering before the battery goes into the case.** If the battery's plug is the wrong way round for yours, change it **one wire at a time**, so that the two bare ends can never touch.

1. Tape the battery to the base with the heat switch touching it. Never press, bend or pierce it.
2. Screw the tray over them with **three M2.5 × 14 mm** screws. No wire may be pinched, or lie across the battery.
3. Lay the electronics on the tray [as described above](#circuit-board). For a hand-wired unit, lay the radio stack and the L76K side by side on 2.5 mm foam tape that does not conduct, with a pad of soft foam on each.
4. Stick the satellite antenna under the roof of the antenna pod, with its receiving side (plain ceramic, not the metal side) **towards the sky**. Nothing of metal may lie above it.
5. Lead its cable through the small hole in the hood's roof. Screw the pod on from inside the hood with the four M2.5 × 8 mm screws.
6. Stick the LoRa antenna aslant inside the hood's end wall below the pod, as the cutaway shows.
7. Screw the sunshade to the hood through the four spacers with the M2.5 × 12 mm screws and nuts. Bond in the panel. Seal its edge, the wire sleeve, the screws and the seam round the pod with neutral-cure silicone. Let it dry for a day.
8. Plug both antennas on. Press the small round plugs on straight, and secure each with a drop of silicone, because this unit gets shaken.
9. Check the battery's + and − with a meter, plug it in, and close the hood with six M2.5 × 10 mm screws.
10. Put it under open sky for a few minutes, and see that a position arrives **before** you bolt it on.

## Fitting it

It is 154 × 49 mm and about 73 mm high, and weighs about 350 g with its bolts. That is too big for a hand tool, but right for the box or store that the tools live in.

**Choose the place:**

- **The panel and the pod must see the sky.** Not under a load, a tarpaulin or a bonnet.
- At an edge, with as little steel as possible beside and above it, so that the LoRa antenna can be heard.
- Away from the exhaust, the engine and other places that get hotter than 60 °C.
- **Away from fuel:** the filler, the tank, its vent and the starter battery. See [the top of this page](#asset-tracker).
- Out of the way of loads, straps, hands and feet, where it cannot be used as a step or a handle, and where it does not cover a light, a number plate or a reflector.

**Bolt it on:**

1. The engine is off, the key is out, and a trailer is chocked.
2. **Never drill a load-bearing frame, a drawbar, a coupling, a brake part or a tank.** Drill only sheet or a bracket that the maker or a workshop agrees to. First look at what lies behind it: cables, brake lines, fuel lines.
3. Use a flat steel surface or plate up to 8 mm thick. On thin sheet, put a steel plate of at least 3 mm behind it. On a tube, first bolt on a flat plate.
4. Drill four 6.5 mm holes, 132 mm apart lengthwise and 26 mm crosswise. Smooth the edges and paint them against rust.
5. From the bottom to the top: the surface, the rubber pads, the case with the four steel sleeves in its ears, a washer and a bolt. Below: a washer and a **new lock nut** on each. Tighten until the washers sit hard on the sleeves and the pads are slightly pressed. The bolts now press on steel and not on plastic.
6. Pull on it hard by hand. It must not move.
7. Stick a label beside it: that this thing is tracked, and whom to ask.

**No magnets, tape or cable ties on anything that goes on a road.** If it falls off, it can hit someone behind. Check the bolts and look for cracks after the first journey, then every month, and after every knock. Replace a base that has cracked or turned chalky.

## Using it

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) with its **current firmware**: versions from before 26 December 2026 do not know this product. The tracker gets its own card on the receiver's web page.
2. Name it after the thing, such as "Trailer 4". Do not use a person's name.
3. Paste the latitude and longitude into any map.

| Name | Meaning |
|---|---|
| `latitude`, `longitude` | The last position found, in degrees |
| `position_age` | For how many minutes that position may have been out of date. 0 while the thing has hardly moved since |
| `disturbed` | Somebody handles or moves it. Stays for at least five minutes, and until a report got through |
| `moving` | Yes when two positions in a row lie more than 100 m apart. It is left out when that is not known yet |
| `sensor_fault` | Sent only when the accelerometer or the satellite receiver does not answer |
| `battery_mv`, `charging`, `battery_low` | Its battery |

**If it was stolen, call the police and do not go after it yourself.** Give them the last position and its time.

### Settings

They can be changed on the receiver's web page, from a LoRaWAN gateway and over USB. A change takes effect after the tracker's next report.

| Name | At first | Meaning |
|---|---|---|
| `period_s` | 3600 | Seconds between the "still here" reports. News comes sooner |
| `sensitivity` | 6 | 1 to 10, where 10 feels the gentlest movements. Lower it if wind or passing lorries give false `disturbed` |

For USB, take the hood off in a dry place. Open the Arduino IDE's Serial Monitor with line ending "New Line" and type `help`. Close it and the tracker starts again with the new settings.

**Try it before you trust it:** shake it by hand for ten seconds, more than a minute after switching it on, and `disturbed` should arrive. Then tow it round the block.

## How it decides

- **Is it being moved?** The accelerometer feels all the time, and the program asks it once a second. Movement in three seconds out of ten starts a journey. A single bump or gust does not. For the first minute after power-up nothing counts, so that you can fit it.
- **When does it look for a position?** About three minutes into the journey, then every ten minutes, and once more when it has been still for three minutes. If three looks in a row stay within 100 m, it shakes on the spot, and one look an hour is enough. A slow creep still counts, because it measures from the first of those places.
- **When it stands still** it rests, and checks its position once a day in case it was moved too gently to be felt. Without a good position it tries every six hours.
- **When does it give up?** After 20 seconds if fewer than 3 satellites are heard well, and after 60 seconds in any case. It gives itself twice as long if it has found no position for 2 hours.
- **When the battery is low** (below 3.55 V) it still tells you that a journey starts, and then reports once an hour. Below 3.3 V it says **only** that a journey starts, without a position, and is silent otherwise until it is charged.

A thing that is lifted very smoothly, or towed off slowly on a soft trailer, may be felt late or not at all.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The home receiver is not a LoRaWAN gateway. The firmware is set to India's IN865 band. For another country, change `LORAWAN_REGION` in `config.h`, and check that your antenna and the home receiver's frequency are allowed there.

1. Connect the tracker by USB and type `show` to see its DevEUI. Register it as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks. It gives the same names as the table above.
3. Make the network server or Boodskap alert you on `disturbed`, and when nothing was heard for three hours.

A tracker that has its keys can also be moved from the receiver's web page. If it cannot join in six tries, it comes back to the receiver by itself.

Settings can be changed with a downlink on port 1. The tracker takes it after its next report.

| JSON, with the formatter | Bytes | What it does |
|---|---|---|
| `{"period_minutes": 60}` | `00 01 A0 38` | Minutes between the "still here" reports, 1 to 720 |
| `{"sensitivity": 8}` | `00 29 10` | Feel gentler movements |
| `{"link": "receiver"}` | `02` | Go back to the receiver |

The tracker keeps within 30 seconds of sending a day, which is The Things Network's fair use limit. Far from the gateway each message takes longer, so on a journey **reports can come less often** than every ten minutes.

## Battery life

**These are estimates. Nothing has been measured.** They are for a 500 mAh cell with 400 mAh usable, **without any sun**, and assume that the D0 pin is cut.

| Per day, standing still | About mAh |
|---|---|
| Satellite receiver resting, 0.36 mA (data sheet) | 8.6 |
| Processor asleep and accelerometer on | 1.5 |
| Reports, a daily look and the cell's own loss | 1.4 |
| **Together** | **11.5** |
| **Lasts** | **about 5 weeks** |

A look for a position takes about 0.15 mAh, so a whole day on the road adds about 10 mAh. In direct sun the panel should refill a day of standing still within an hour. In a shed it does not charge at all: charge it by USB every month, with the hood off, in a dry place, on a surface that cannot burn and while somebody is there. That takes about 10 hours. The heat switch stops charging by the sun above 40 °C, but not charging by USB.

If the program hangs, a watchdog in the chip restarts it within 15 minutes.

## Limits and cautions

- **Not a safety device and not a certified alarm,** and not for explosive areas: see [the top of this page](#asset-tracker).
- **It does not prevent theft.** Anyone with a spanner can take it off, and anyone can put metal over it or carry the thing out of range.
- **People.** Even a tracker on a thing can show where a person works and rests. Tell them, keep the positions only as long as you need them, let only those see them who have to, and look up the law on data protection and on staff where you are.
- **Privacy.** Reports to the home receiver are signed, so they cannot be forged without your key, but they are **not encrypted**. Anyone in range with a similar radio can read where your equipment stands. LoRaWAN encrypts them.
- **Heat.** The strength was worked out at 60 °C. A dark steel deck in the sun can come close to that, and an engine cover can go beyond it. The cell should stay below 45 °C while it charges and 60 °C at any time.
- **Rain.** The case sheds rain but is not sealed. No test for its rating was made. Never clean it with a pressure washer. If water got in, unplug the battery and do not charge it.
- **Battery.** Do not use a swollen, dented or unprotected cell. After a crash or a hard knock, take the unit off, keep it outside away from anything that burns, and do not charge it.
- **Radio rules.** The link to the receiver uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.
- **Vehicle rules.** Whether you may add a part to a road vehicle or trailer, and how, depends on where you are. Ask first.

**What was simulated,** on the 3D model with the plastic at 60 °C and for brief loads. Our goal was an estimated margin of 2. None of it is a physical test:

| Load | Margin, good print |
|---|---|
| Pulled straight off, 200 N (about 20 kg) | 4.7 |
| Pushed from the side, 200 N | 3.2 |
| Pushed lengthwise, 200 N | 5.7 |
| Hood pulled up by its roof, 100 N | 2.6 |
| Antenna pod pulled up, 100 N | 5.8 |

A print with badly bonded layers can be about three times weaker, and then most of these margins are gone. **Long shaking on the road, stones, crashes and drops were not simulated,** and neither were the bolts, screws and sleeves. By hand we worked out that a road shock of 10 to 20 g pulls with 30 to 60 N. Do not lean on it, step on it or lift anything by it.

## Packaging

![The open box from above, with the asset tracker and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 205 x 185 x 115 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

This design is free to take and improve. What we would do next:

**Test what is untested**

- The print, the wiring, the radio range on steel, and how well it finds satellites on a trailer, beside a lorry and under trees.
- Days on a shaker table, with the road and engine shaking that the standards below describe, then a look at the bolts, the solder joints and the small antenna plugs.
- False and missed `disturbed` on real sites: wind, lorries passing, a generator starting, a slow tow.
- Rain, a pressure washer, a week in the sun on dark steel, and battery life in a shed.

**Improve**

- **Add a way to reach further,** such as LTE-M or NB-IoT, for things that leave the radio's range.
- **Cut the satellite receiver's power** with a small transistor, and keep only its memory alive. It uses three quarters of the energy while it stands still.
- **Encrypt the home link** and give each unit its own secret key.
- **Notice when the unit itself is taken off,** and use bolts that need a special key.
- **A home zone** with a warning when the thing leaves it, and a map.
- **Store positions** while out of range, and send them later.
- A moulded, sealed case (IP67 or better) with metal inserts, and a cell that stands more heat, such as iron phosphate.
- One board with its own certified radio module, in place of the carrier board and the three bought ones.

**Standards and approvals to look at** (a starting point: we have not checked the design against them)

| Subject | Where to look |
|---|---|
| Shaking and shock on vehicles | ISO 16750-3, IEC 60068-2-64, IEC 60068-2-27 |
| Water and dust | IEC 60529 (IP rating) |
| Electronics on vehicles | UN Regulation No. 10, India's AIS-004 |
| Tracking devices on public vehicles | India's AIS-140. This is not such a device |
| Explosive areas | IEC 60079 series, ATEX in Europe, PESO in India |
| Electronics in general | IEC 62368-1 |
| Radio | Equipment type approval from the WPC wing in India, EN 300 220 and EN 303 413 (satellite receivers) in Europe, FCC Part 15 in the USA, which uses another band |
| Battery | IS 16046 / IEC 62133-2 and India's BIS registration, UN 38.3 for transport |
| Personal data | India's Digital Personal Data Protection Act, the GDPR in Europe |
| Materials and waste | RoHS, India's e-waste and battery waste rules |
| Connected products | ETSI EN 303 645, LoRaWAN certification by the LoRa Alliance |

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/asset_tracker`](firmware/asset_tracker) | The program. `asset_tracker.ino` and `asset_watch.h` are about the thing. `satellites.h` and `nmea.h` read the L76K and come from the [pet finder](https://github.com/boodskap/pet-finder). `wake_up.h`, `vibration.h` and `shake_math.h` come from the [shake sensor](https://github.com/boodskap/shake-sensor). `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the source of the 3D model with its strength tests, and the [circuit board](hardware/pcb) |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has an MIT license too.
