// Plant Monitor — مراقب النباتات الذكي
// Copyright (c) 2026 على تكّة (alatekka.com). Licensed under CC BY-NC-SA 4.0.

// =====================================================================
//  Plant Monitor - 3D printed "copper tape" PCB for ESP32-C3 SuperMini
//  5 soil sensors + 5 pump drivers.
//
//  Print in ABS, traces face up. Cover the top with 50 mm copper tape,
//  press it onto the raised traces and cut away everything that is not on
//  a trace. Holes go through for 2.54 mm parts.
//
//  Top view (X right, Y up). The C3 sits chip side up, USB-C at the top:
//     C3 left row  (top->bottom): G5 G6 G7 G8 G9 G10 G20 G21
//     C3 right row (top->bottom): 5V GND 3V3 G4 G3 G2 G1 G0
//
//  Sensors (middle, right): 5 horizontal 3-pin male headers.
//     left pin AOUT (yellow), middle VCC (red), right GND (black)
//     rows top->bottom: Mint, Cactus 1..4  -> G4, G3, G2, G1, G0
//
//  Pumps (bottom): 5 rows, top->bottom Mint, Cactus 1..4 -> G5 G6 G7 G10 G20
//     each row: 470R base resistor, NPN (S8050 / 2N2222, E-B-C) standing with
//     C on top, B middle, E bottom (flat face toward the pump header),
//     2-pin pump header (left = pump -, right = pump +),
//     1N4007/1N5819 across the pump (stripe = cathode on the + side).
//     One 470 uF / 10 V capacitor at the bottom right (+ left, - right).
//
//  DHT11 (air temperature / humidity): 3-pin header above the sensors,
//     left DATA (G9), middle VCC (3V3), right GND - same order as the sensors.
//
//  Top copper : GND bus, 5 sensor signals, 5 pump drivers (no crossings).
//  Underside  : two grooves for insulated wires
//     A: G21 -> the 5 sensor VCC pins (sensors powered only while reading)
//     B: 5V  -> the 5 pump + pins, the 5 diode cathodes and the capacitor +
//     C: G9  -> DHT11 DATA
// =====================================================================

$fn = 32;

// ---------------- board -------------------------------------------------
board_w  = 48;      // one strip of 50 mm copper tape
board_h  = 112;
board_t  = 2.0;     // base thickness
trace_h  = 0.8;     // how far traces stand up
corner_r = 3;

pin_d    = 1.15;    // header pins, resistor/diode/transistor leads
cap_d    = 1.0;
mount_d  = 3.3;     // M3
pitch    = 2.54;

w_bus    = 2.5;     // GND bus
w_lane   = 1.6;     // long signal lanes
w_pin    = 1.3;     // pieces between 2.54 mm pins
pad_d    = 2.0;
groove_w = 1.6;
groove_d = 1.0;

// ---------------- ESP32-C3 SuperMini ------------------------------------
xl = 6.26;                  // left pin row
xr = xl + 15.24;            // right pin row
y1 = 107.78;                // pin 1 (USB end)
function cy(n) = y1 - (n - 1) * pitch;
// right row: 1=5V 2=GND 3=3V3 4=G4 5=G3 6=G2 7=G1 8=G0
// left row : 1=G5 2=G6 3=G7 4=G8 5=G9 6=G10 7=G20 8=G21

gnd_x = 45.75;              // GND bus along the right edge

// ---------------- sensors ------------------------------------------------
s_y     = [84.32, 79.24, 74.16, 69.08, 64.0];   // Mint, C1..C4
s_ax    = 37.5;                                 // AOUT pin x
s_vx    = s_ax + pitch;                         // VCC
s_gx    = s_ax + 2 * pitch;                     // GND
s_lane  = [34.5, 31.9, 29.3, 26.7, 24.1];       // lane x per sensor
s_pin   = [4, 5, 6, 7, 8];                      // C3 right-row pin per sensor

// ---------------- DHT11 --------------------------------------------------
d_y     = 96.35;                                // between C3 pins G9 and G10

// ---------------- pumps --------------------------------------------------
p_y     = [54, 43, 32, 21, 10];                 // base level of each row
p_lane  = [18.6, 16.2, 13.8, 11.4, 9.0];        // lane x per pump
p_pin   = [1, 2, 3, 6, 7];                      // C3 left-row pin per pump
r1_x    = 21.0;                                 // resistor holes (7.62 apart)
r2_x    = r1_x + 7.62;
q_x     = 31.5;                                 // transistor column
hm_x    = 39.5;                                 // pump - pin / diode anode
hp_x    = hm_x + pitch;                         // pump + pin / diode cathode
cap_y   = 3.5;

mounts = [[3.5, 3.5], [26, 3.5], [3.2, 109.2], [44.8, 109.7]];

// =====================================================================
module seg(a, b, w) {
    hull() {
        translate([a[0], a[1], 0]) cylinder(d = w, h = trace_h);
        translate([b[0], b[1], 0]) cylinder(d = w, h = trace_h);
    }
}
module path(pts, w) { for (i = [0 : len(pts) - 2]) seg(pts[i], pts[i + 1], w); }
module pad(p, d = pad_d) { translate([p[0], p[1], 0]) cylinder(d = d, h = trace_h); }

module traces() {
    // ---- GND: C3 GND pin -> right edge bus -> sensors and pump emitters
    seg([xr, cy(2)], [gnd_x, cy(2)], w_pin);
    pad([xr, cy(2)]);
    seg([gnd_x, cy(2)], [gnd_x, cap_y], w_bus);
    pad([gnd_x, cap_y], 2.6);

    // ---- sensors
    for (i = [0 : 4]) {
        py = cy(s_pin[i]);
        path([[xr, py], [s_lane[i], py]], w_pin);
        path([[s_lane[i], py], [s_lane[i], s_y[i]], [s_ax, s_y[i]]], w_lane);
        pad([xr, py]);
        pad([s_ax, s_y[i]]);
        pad([s_vx, s_y[i]]);                    // VCC: wire A underneath
        seg([s_gx, s_y[i]], [gnd_x, s_y[i]], w_pin);
        pad([s_gx, s_y[i]]);
    }

    // ---- DHT11: VCC from 3V3 on top, GND to the bus, DATA by wire C below
    path([[xr, cy(3)], [s_vx, cy(3)], [s_vx, d_y]], w_pin);
    pad([xr, cy(3)]);
    pad([s_ax, d_y]); pad([s_vx, d_y]); pad([s_gx, d_y]);
    seg([s_gx, d_y], [gnd_x, d_y], w_pin);

    // ---- pumps
    for (i = [0 : 4]) {
        y  = p_y[i];
        py = cy(p_pin[i]);
        path([[xl, py], [p_lane[i], py]], w_pin);
        path([[p_lane[i], py], [p_lane[i], y], [r1_x, y]], w_lane);
        pad([xl, py]);
        pad([r1_x, y]);
        seg([r2_x, y], [q_x, y], w_pin);                        // R -> base
        pad([r2_x, y]); pad([q_x, y]);
        seg([q_x, y + pitch], [hm_x, y + pitch], w_pin);        // C -> pump -
        pad([q_x, y + pitch]); pad([hm_x, y + pitch]);
        seg([q_x, y - pitch], [gnd_x, y - pitch], w_pin);       // E -> GND
        pad([q_x, y - pitch]);
        seg([hm_x, y + pitch], [hm_x, y + 2 * pitch], w_pin);   // diode anode
        seg([hp_x, y + pitch], [hp_x, y + 2 * pitch], w_pin);   // diode cathode / pump +
        pad([hm_x, y + 2 * pitch]); pad([hp_x, y + pitch]); pad([hp_x, y + 2 * pitch]);
    }
    pad([hp_x, cap_y]);                                         // capacitor +
}

module all_holes() {
    for (n = [1 : 8]) {
        translate([xl, cy(n), -1]) cylinder(d = pin_d, h = 10);
        translate([xr, cy(n), -1]) cylinder(d = pin_d, h = 10);
    }
    for (y = concat(s_y, [d_y])) for (x = [s_ax, s_vx, s_gx]) translate([x, y, -1]) cylinder(d = pin_d, h = 10);
    for (y = p_y) {
        for (x = [r1_x, r2_x]) translate([x, y, -1]) cylinder(d = pin_d, h = 10);
        for (dy = [-pitch, 0, pitch]) translate([q_x, y + dy, -1]) cylinder(d = pin_d, h = 10);
        for (x = [hm_x, hp_x], dy = [pitch, 2 * pitch]) translate([x, y + dy, -1]) cylinder(d = pin_d, h = 10);
    }
    translate([hp_x, cap_y, -1]) cylinder(d = cap_d, h = 10);
    translate([gnd_x, cap_y, -1]) cylinder(d = cap_d, h = 10);
    for (m = mounts) translate([m[0], m[1], -1]) cylinder(d = mount_d, h = 10);
}

// underside grooves for the two insulated wires
groove_a = [[xl, cy(8)], [xl, 87.3], [s_vx, 87.3], [s_vx, s_y[4]]];                    // G21 -> sensor VCC
groove_b = [[xr, cy(1)], [24, 106.5], [46.2, 106.5], [46.2, 59.6], [hp_x, 59.6], [hp_x, cap_y]]; // 5V -> pumps
groove_c = [[xl, cy(5)], [xl, d_y], [s_ax, d_y]];                                      // G9 -> DHT DATA
module groove(pts, w = groove_w) {
    for (i = [0 : len(pts) - 2])
        hull() {
            translate([pts[i][0], pts[i][1], -1]) cylinder(d = w, h = 1 + groove_d);
            translate([pts[i + 1][0], pts[i + 1][1], -1]) cylinder(d = w, h = 1 + groove_d);
        }
}

// engraved labels (copper does not stick in them)
names = ["M", "1", "2", "3", "4"];
module label(t, p, s = 2.4, h = "center") {
    translate([p[0], p[1], board_t - 0.6])
        linear_extrude(1) text(t, size = s, halign = h, valign = "center", font = "Liberation Sans:style=Bold");
}
module labels() {
    for (i = [0 : 4]) {
        label(names[i], [s_ax + pitch, s_y[i] - 2.55], 1.9);   // under each sensor row
        label(names[i], [36.2, p_y[i] - 0.1], 2.4);            // left of each pump header
    }
    label("+", [hp_x - 2.6, cap_y], 2.0);
    label("AIR", [s_vx, d_y - 2.55], 1.7);                     // DHT11 header                       // capacitor +
}

module rounded_board() {
    hull() for (x = [corner_r, board_w - corner_r], y = [corner_r, board_h - corner_r])
        translate([x, y, 0]) cylinder(r = corner_r, h = board_t);
}

difference() {
    union() {
        rounded_board();
        translate([0, 0, board_t]) traces();
    }
    all_holes();
    groove(groove_a);
    groove(groove_b);
    groove(groove_c, 1.2);   // passes between C3 pins
    labels();
}
