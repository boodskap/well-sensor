# Packaging for the well level sensor

A snug cardboard box with a custom thermocol (EPS) insert, cut from flat sheets. Any box maker can make the box, and the sheets need no mould.

> **This is a design. No box or sheet has been cut, and nothing has been drop-tested.** Make one by hand from the paper patterns first, try the fit, and change what does not suit.

![The open box from above, with the well level sensor and its parts in their pockets](../docs/images/packaging_open.png)

![The package taken apart: top sheet, contents, pocket sheets, bottom sheet and box](../docs/images/packaging_exploded.png)

## The box

| | |
|---|---|
| Inside | 375 x 270 x 175 mm |
| Outside, about | 381 x 276 x 187 mm |
| Type | Regular slotted box, FEFCO 0201, closed with tape |
| Cardboard | 3-ply (B flute, about 3 mm) |
| Weight when packed, estimated | 1.6 kg. By volume (÷ 5000) a courier may count 3.9 kg |

[`box.dxf`](box.dxf) is the flat box for the box maker. Red is cut and blue is creased. Allowances for the creases differ between machines, so let the maker check the inside size.

## The thermocol sheets

| Sheet | Thickness | File |
|---|---|---|
| 1. Bottom sheet | 27 mm | [`1_bottom_sheet_27mm.dxf`](foam/1_bottom_sheet_27mm.dxf) |
| 2. Pocket sheet | 76 mm | [`2_pocket_sheet_76mm.dxf`](foam/2_pocket_sheet_76mm.dxf) |
| 3. Pocket sheet | 20 mm | [`3_pocket_sheet_20mm.dxf`](foam/3_pocket_sheet_20mm.dxf) |
| 4. Pocket sheet | 10.5 mm | [`4_pocket_sheet_10p5mm.dxf`](foam/4_pocket_sheet_10p5mm.dxf) |
| 5. Pocket sheet | 14.5 mm | [`5_pocket_sheet_14p5mm.dxf`](foam/5_pocket_sheet_14p5mm.dxf) |
| 6. Top sheet | 27 mm | [`6_top_sheet_27mm.dxf`](foam/6_top_sheet_27mm.dxf) |

All sheets are 375 x 270 mm, density 15 kg/m³. Sheet 1 goes in first. Each sheet is cut straight through, with a hot wire, a CNC cutter or a sharp knife. If a thickness is not sold, glue thinner sheets together with a glue made for EPS. Other glues dissolve it.

[`templates_full_size.pdf`](templates_full_size.pdf) has the box, what is printed on it, and every sheet at full size. Print it at 100 % and check the 100 mm line first. [`foam/stl`](foam/stl) has the sheets as 3D models.

The pockets follow the product with 0.5 mm of play. The wider notches are for your fingers. The holes in the top and bottom sheets are on purpose too: the product rests on the foam around them. Without them the foam would be too stiff for such a light product, so do not fill them.

## What goes in

| Pocket | Contents |
|---|---|
| Well level sensor | The complete unit, with its battery |
| Level sender | The part itself, in a thin bag |
| Sender cable | The sender's 5 m cable, with its air tube not kinked |
| Small parts bag | Cover screws and plugs |

A USB charger and cable are not included.

## Before you pack

1. Test the unit, and let it dry and cool.
2. Charge the battery to about 30 %, not full.
3. **Switch it off.** Open the hood, pull the battery's plug, and cover the plug with tape. Close the hood again. The customer plugs it in before mounting it.
4. Put the unit in a thin polypropylene or paper bag, so that no foam crumbs get in. Smooth the bag flat, because the pocket is close.
5. Put every cable in a polypropylene or paper bag. Soft PVC cable and thermocol damage each other when they touch for a long time.

## Packing

1. Fold the box and tape its bottom.
2. Glue sheets 1 to 5 on top of each other with a glue made for EPS. That holds narrow bridges in place and saves time later.
3. Put the glued block in, with sheet 1 at the bottom.
4. Put every part in its pocket. Do not press: if it needs force, trim the foam. Lay the cable that joins two parts in the slot between their pockets.
5. Lay a card on top with the first steps, how to switch it on, and a link to this repository.
6. Put in the top sheet, sheet 6. The flaps should close flat, without bulging.
7. Close the box with tape and shake it. Nothing may move.

## How well it protects

The well level sensor sits 25 mm or more from the cardboard on every side. In a fall from 76 cm, the usual test height for parcels under 10 kg, the well level sensor would feel about 70 to 80 g, by our calculation.

The calculation is for the first part in the table above alone, with foam that crushes at 100 kPa. It has not been tested. [How it was worked out](https://github.com/boodskap/lora-receiver/blob/main/packaging/COMMON.md#how-well-it-protects)

## Sending the battery

The box holds one lithium battery (503035, 500 mAh, 1.9 Wh), built into the product. For shipping that is **UN 3481, lithium ion batteries contained in equipment**. The battery is small enough for the simpler rules that carriers have for small batteries. The box has a space for the battery mark, which is needed in some cases.

Rules change every year and carriers add their own. **Ask the carrier before you send one,** above all by air. [What we found](https://github.com/boodskap/lora-receiver/blob/main/packaging/COMMON.md#sending-the-battery)

## Before you sell it

Fill in the maker's panel on the box. Check the rules for thermocol in your state, and do real drop tests. The [common packaging notes](https://github.com/boodskap/lora-receiver/blob/main/packaging/COMMON.md) cover all of this, and materials that can replace thermocol.
