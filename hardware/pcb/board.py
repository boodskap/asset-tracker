"""Asset tracker board for the solar case. x and y are the case's own (0, 0 is the middle under the solar panel)."""
from boardkit import Board, run
# An L beside the satellite receiver, which lies on the tray itself (x -24 to 1, y -19 to 0)
b = Board("asset_tracker", "Asset tracker board", version="0.1", date="2026-12-26",
          outline=[(7.9, -20), (34, -20, 4.5), (34, 20, 4.5), (-17.9, 20), (-17.9, 1.6), (7.9, 1.6, 0)],
          notes=["Pins as in asset_tracker.ino: D0 wakes the satellite receiver (LOW = rest), D6 sends to it, D7 listens.",
                 "The satellite receiver (Seeed L76K module for XIAO) is not on this board. Five short wires go to it, by their names."])
# The radio boards' pins keep clear of the tray's steel screw heads at (31, 15.5) and (31, -15.5): don't move them outward
b.core(xiao=(20.1, 9.6), wio=(20.1, -9.0), rot=-90, d0="GPS_WAKE", d6="GPS_RX", d7="GPS_TX")
b.battery(plug=(-15.3, 14.0), fet=(13.7, 10.4), res=(13.9, 6.8))
b.solar(panel=(-7.8, 13.9), switch=(0.6, 13.9), zener=(16.1, -6.4), schottky=(19.7, -6.4), zener_rot=90, schottky_rot=90)
G = "Satellite receiver"
b.add("J4", "Connector_Generic:Conn_01x05", "Connector_PinHeader_2.54mm:PinHeader_1x05_P2.54mm_Vertical", "L76K",
      {1: "+3V3", 2: "GND", 3: "GPS_RX", 4: "GPS_TX", 5: "GPS_WAKE"}, (-13.4, 3.4), 90, "", "5 holes for the wires of the L76K satellite module", G,
      {1: "3V3", 2: "G", 3: "RX", 4: "TX", 5: "WUP"}, bom=False)
b.cap("C3", "10uF", {1: "+3V3", 2: "GND"}, (4.2, 4.6), 90, "0805", "X5R 10 V", G)
b.radio_caps(c10u=(27.9, -5.0), c100n=(24.0, -9.2), rot10=90)
run(b)
