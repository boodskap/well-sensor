"""Well level sensor board for the shared solar case. x and y are the case's own (middle of the base = 0, 0)."""
import boardkit
from boardkit import Board, run
# The converter is fed through a transistor, which KiCad's check does not take for a supply. Its input
# is therefore marked as an ordinary pin. The library is read once, so this stays inside this board.
boardkit.symbol("Regulator_Switching:MT3608")
for s in boardkit.kids(boardkit._libs["Regulator_Switching"], "symbol"):
    if boardkit.bare(s[1]) == "MT3608":
        for unit in boardkit.kids(s, "symbol"):
            for pin in boardkit.kids(unit, "pin"):
                if boardkit.bare(boardkit.kids(pin, "number")[0][1]) == "5": pin[1] = "passive"
# The whole tray, but for the corner where the wires come up
b = Board("well_sensor", "Well level sensor board", version="0.3",
          outline=[(-33, -20, 4.5), (34, -20, 4.5), (34, 20, 4.5), (-17.9, 20), (-17.9, 9.8, 0), (-33, 9.8)],
          notes=["Pins as in well_sensor.ino: D6 HIGH = sender on, D0 sender's current across 100 ohm.",
                 "15 V is set by R7 and R8: 0.6 V x (1 + 240k / 10k). Nothing to adjust."])
# The radio boards' pins keep clear of the tray's steel screw heads at (31, 15.5) and (31, -15.5): don't move them outward
b.core(xiao=(19.4, 9.6), wio=(19.4, -9.0), rot=-90, d0="LEVEL", d6="SENDER_ON", d7=None)
b.battery(plug=(-15.3, 14.0), fet=(13.0, 10.4), res=(13.2, 6.4))
b.solar(panel=(-7.8, 13.9), switch=(0.6, 13.9), zener=(15.8, -6.4), schottky=(19.4, -6.4), zener_rot=90, schottky_rot=90)
b.radio_caps(c10u=(27.6, -5.0), c100n=(23.7, -9.2), rot10=90)

S = "Switches the battery to the step-up converter"
b.add("Q2", "Transistor_BJT:SS8550", "Package_TO_SOT_SMD:SOT-23", "SS8550", {1: "Q2_B", 2: "BAT+", 3: "BOOST_PWR"}, (3.0, 4.6), 180, "SS8550", "PNP transistor, SOT-23, pins 1 B, 2 E, 3 C", S)
b.res("R2", "10k", {1: "BAT+", 2: "Q2_B"}, (7.0, 7.4), 90, block=S)
b.res("R3", "470", {1: "Q2_B", 2: "Q3_C"}, (7.0, 2.6), 90, block=S)
b.add("Q3", "Transistor_BJT:BC847", "Package_TO_SOT_SMD:SOT-23", "BC847", {1: "Q3_B", 2: "GND", 3: "Q3_C"}, (3.0, -1.0), 180, "BC847B", "NPN transistor, SOT-23, pins 1 B, 2 E, 3 C", S)
b.res("R4", "10k", {1: "SENDER_ON", 2: "Q3_B"}, (7.0, -2.2), 90, block=S)
b.res("R5", "100k", {1: "Q3_B", 2: "GND"}, (3.0, -4.8), 0, block=S)

U = "Step-up converter, 15 V"
b.cap("C3", "22uF", {1: "BOOST_PWR", 2: "GND"}, (-2.6, 7.6), 0, "1206", "X5R 10 V", U)
b.add("L1", "Device:L", "Inductor_SMD:L_Changjiang_FNR6028S", "22uH", {1: "BOOST_PWR", 2: "SW_PWR"}, (-4.6, 2.2), 180, "FNR6028S220MT", "Inductor 22 uH, at least 1 A, 6 x 6 mm", U)
b.add("U3", "Regulator_Switching:MT3608", "Package_TO_SOT_SMD:SOT-23-6", "MT3608", {1: "SW_PWR", 2: "GND", 3: "FB", 4: "BOOST_PWR", 5: "BOOST_PWR", 6: None}, (-4.6, -4.6), 0, "MT3608", "Step-up converter, SOT-23-6", U)
b.add("D3", "Diode:SS14", "Diode_SMD:D_SMA", "SS14", {1: "V15_PWR", 2: "SW_PWR"}, (-12.6, 1.6), 0, "SS14", "Schottky diode 40 V 1 A, SMA", U)
b.cap("C4", "10uF", {1: "V15_PWR", 2: "GND"}, (-12.6, -2.4), 0, "1206", "X5R 35 V", U)
b.cap("C5", "10uF", {1: "V15_PWR", 2: "GND"}, (-12.6, -5.4), 0, "1206", "X5R 35 V", U)
b.res("R7", "240k", {1: "V15_PWR", 2: "FB"}, (-9.6, -9.4), 0, block=U)
b.res("R8", "10k", {1: "FB", 2: "GND"}, (-4.6, -9.4), 0, block=U)

W = "Level sender in the well, 4 to 20 mA"
b.add("F1", "Device:Polyfuse", "Fuse:Fuse_BelFuse_0ZRE0005FF_L8.3mm_W3.8mm", "50mA 60V", {1: "V15_PWR", 2: "SENDER_PWR"}, (-16.6, -11.6), 180, "RXEF005", "Resettable fuse, 50 mA hold, 60 V, pins 5.1 mm apart", W)
b.add("D4", "Diode:SMAJ16A", "Diode_SMD:D_SMA", "SMAJ16A", {1: "SENDER_PWR", 2: "GND"}, (-20.6, -4.6), 90, "SMAJ16A", "Surge diode 16 V, one way, SMA", W)
b.res("R9", "100", {1: "SENSE", 2: "GND"}, (-18.6, 2.5), 90, "1206", block=W)
# The same on the return wire. 16 V, so that a shorted sender (15 V, until F1 opens) does not burn it
b.add("D5", "Diode:SMAJ16A", "Diode_SMD:D_SMA", "SMAJ16A", {1: "SENSE", 2: "GND"}, (-22.8, 4.0), 90, "SMAJ16A", "Surge diode 16 V, one way, SMA", W)
b.res("R10", "47k", {1: "SENSE", 2: "LEVEL"}, (-17.4, 6.4), 0, block=W)
b.cap("C6", "100nF", {1: "LEVEL", 2: "GND"}, (3.0, -8.4), 0, "0805", "X7R 16 V", W)
b.jst("J4", "XH", 4, "SENDER", {1: "SENDER_PWR", 2: None, 3: "SENSE", 4: "GND"}, (-29.4, -3.2), 90, {1: "+", 3: "-", 4: "SCR"}, W)
run(b)
