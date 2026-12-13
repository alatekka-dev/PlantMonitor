// =====================================================================
//  Plant Monitor v3 - 3D printed single-sided "copper tape" PCB
//  ESP32-C3 SuperMini + 4 soil sensors + DHT11 + 4 optional pumps + mist
//
//  v3: soil socket 3 is gone. G2 has a pull-up on the ESP32-C3 SuperMini, so
//  a soil sensor cannot be read there. The plants keep their numbers
//  (1, 2, 4, 5) and output 3 (G7) is marked MIST: it switches a mist maker.
//  (c) 2026 alatekka.com - CC BY-NC-SA 4.0
//
//  TOP    (component side): parts, wire grooves, engraved outlines & labels.
//  BOTTOM (solder side)   : raised traces -> cover with 50 mm copper tape,
//                           cut away everything that is not a trace, solder.
//
//  Total thickness 2.0 mm (1.4 base + 0.6 traces): the short side of a
//  standard 2.54 mm header (about 3 mm) sticks out about 1 mm under the
//  copper for soldering.
//
//  Wire grooves (top): every groove starts and ends in its own 1.0 mm hole.
//  Push the wire (30 AWG wire-wrap, 0.5 mm) down that hole; underneath the
//  hole sits on a copper stub that runs to the pin of the same net, so the
//  wire end is soldered together with that leg.
//     A  : G21 -> sensor VCC (the 4 VCC pins are joined by copper underneath)
//     C  : G9  -> DHT11 DATA
//     B0 : 5V  -> pump 1 +            (output 3 is the mist maker)
//     B1..B4 : pump n + -> pump n+1 +   (hop over the transistor emitter line)
//     B5 : pump 5 + -> capacitor +
//
//  Pin mapping (seen from the top):
//     C3 left row  (USB end first): G5 G6 G7 G8 G9 G10 G20 G21
//     C3 right row (USB end first): 5V GND 3V3 G4 G3 G2 G1 G0
//  Print it TOP FACE DOWN (traces up). PRINT = true exports that way.
// =====================================================================

PRINT = true;
$fn = 40;

// ---------------- board -------------------------------------------------
board_w  = 48;
board_h  = 112;
board_t  = 1.4;     // base
trace_h  = 0.6;     // traces stand out under the base
corner_r = 3;

pin_d    = 1.0;     // header pins (0.64 sq), resistor/diode/transistor leads
via_d    = 0.9;     // wire holes at the groove ends
cap_d    = 1.0;
mount_d  = 3.3;     // M3
pitch    = 2.54;

w_bus    = 2.6;
w_lane   = 1.6;
w_pin    = 1.3;
pad_d    = 2.6;     // round pads (no neighbour at 2.54)
PV       = [3.0, 2.0];   // oval pad, pins in a vertical column
PH       = [2.0, 3.0];   // oval pad, pins in a horizontal row
via_pad  = 2.2;

groove_w = 1.0;
groove_d = 0.7;
silk_d   = 0.4;     // engraving depth on the top face
silk_w   = 0.6;     // outline line width

// ---------------- ESP32-C3 SuperMini ------------------------------------
xl = 6.26;
xr = xl + 15.24;
y1 = 107.78;
function cy(n) = y1 - (n - 1) * pitch;

gnd_x = 45.75;

// ---------------- sensors / DHT11 ---------------------------------------
s_y    = [84.32, 79.24, 74.16, 69.08, 64.0];
s_ax   = 37.5;
s_vx   = s_ax + pitch;
s_gx   = s_ax + 2 * pitch;
s_lane = [34.5, 31.9, 29.3, 26.7, 24.1];
s_pin  = [4, 5, 6, 7, 8];
s_use  = [0, 1, 3, 4];       // soil sockets that exist (socket 3 / G2 is left out)
mist_i = 2;                  // this output switches the mist maker
d_y    = 96.35;

// ---------------- pumps --------------------------------------------------
p_y    = [54, 43, 32, 21, 10];
p_lane = [18.6, 16.2, 13.8, 11.4, 9.0];
p_pin  = [1, 2, 3, 6, 7];
r1_x   = 21.0;
r2_x   = r1_x + 7.62;
q_x    = 31.5;
hm_x   = 39.5;
hp_x   = hm_x + pitch;
cap_y  = 3.5;

mounts = [[3.5, 3.5], [26, 3.5], [3.2, 109.2], [44.8, 109.7]];

// ---------------- wire holes and their grooves -----------------------------
xv = xl - 2.4;                                   // left of the C3 left row
v_g21 = [xv, cy(8)];       v_vcc = [s_vx, 87.3];
v_g9  = [xv, cy(5)];       v_dht = [s_ax, 93.81];
v_5v  = [xr, 110.2];       v_p1  = [hp_x, 61.2];
function v_top(i) = [hp_x, p_y[i] + 0.1];        // under pump i + pin
function v_low(i) = [hp_x, p_y[i] - 4.6];        // above pump i+1 diode cathode
v_cap = [hp_x, 5.6];

// [via, pin it is soldered to]
vias = concat(
    [[v_g21, [xl, cy(8)]], [v_vcc, [s_vx, s_y[0]]],
     [v_g9, [xl, cy(5)]], [v_dht, [s_ax, d_y]],
     [v_5v, [xr, cy(1)]], [v_p1, [hp_x, p_y[0] + 2 * pitch]],
     [v_cap, [hp_x, cap_y]]],
    [for (i = [0 : 4]) [v_top(i), [hp_x, p_y[i] + pitch]]],
    [for (i = [0 : 3]) [v_low(i), [hp_x, p_y[i + 1] + 2 * pitch]]]);

grooves = concat(
    [[v_g21, [xv, 87.3], v_vcc],                                  // A
     [v_g9, [xv, 93.81], v_dht],                                  // C
     [v_5v, [24, 106.5], [46.4, 106.5], [46.4, 61.2], v_p1],      // B0
     [v_top(4), v_cap]],                                          // B5
    [for (i = [0 : 3]) [v_top(i), v_low(i)]]);                    // B1..B4

// =====================================================================
//  bottom copper (drawn from the top view, hanging under the base)
module seg(a, b, w) {
    hull() {
        translate([a[0], a[1], -trace_h]) cylinder(d = w, h = trace_h);
        translate([b[0], b[1], -trace_h]) cylinder(d = w, h = trace_h);
    }
}
module path(pts, w) { for (i = [0 : len(pts) - 2]) seg(pts[i], pts[i + 1], w); }
module pad(p, d = pad_d) {          // d: number = round, [sx, sy] = oval
    if (is_list(d)) {
        r = min(d) / 2;
        hull() for (s = [-1, 1]) translate([p[0] + s * (d[0] / 2 - r), p[1] + s * (d[1] / 2 - r), -trace_h]) cylinder(r = r, h = trace_h);
    } else translate([p[0], p[1], -trace_h]) cylinder(d = d, h = trace_h);
}

module traces() {
    // GND
    seg([xr, cy(2)], [gnd_x, cy(2)], w_pin);
    seg([gnd_x, cy(2)], [gnd_x, cap_y], w_bus);
    pad([gnd_x, cap_y], 2.8);
    // every C3 pin gets a pad (mechanical strength)
    for (n = [1 : 8]) { pad([xl, cy(n)], PV); pad([xr, cy(n)], PV); }

    // sensors
    for (i = s_use) {
        py = cy(s_pin[i]);
        path([[xr, py], [s_lane[i], py]], w_pin);
        path([[s_lane[i], py], [s_lane[i], s_y[i]], [s_ax, s_y[i]]], w_lane);
        pad([s_ax, s_y[i]], PH);
        pad([s_vx, s_y[i]], PH);
        seg([s_gx, s_y[i]], [gnd_x, s_y[i]], w_pin);
        pad([s_gx, s_y[i]], PH);
    }
    seg([s_vx, s_y[0]], [s_vx, s_y[4]], w_pin);          // sensor VCC column

    // DHT11
    path([[xr, cy(3)], [s_vx, cy(3)], [s_vx, d_y]], w_pin);
    pad([s_ax, d_y], PH); pad([s_vx, d_y], PH); pad([s_gx, d_y], PH);
    seg([s_gx, d_y], [gnd_x, d_y], w_pin);

    // pumps
    for (i = [0 : 4]) {
        y  = p_y[i];
        py = cy(p_pin[i]);
        path([[xl, py], [p_lane[i], py]], w_pin);
        path([[p_lane[i], py], [p_lane[i], y], [r1_x, y]], w_lane);
        pad([r1_x, y]);
        seg([r2_x, y], [q_x, y], w_pin);
        pad([r2_x, y]); pad([q_x, y], PV);
        seg([q_x, y + pitch], [hm_x, y + pitch], w_pin);
        pad([q_x, y + pitch], PV); pad([hm_x, y + pitch], PH);
        seg([q_x, y - pitch], [gnd_x, y - pitch], w_pin);
        pad([q_x, y - pitch], PV);
        seg([hm_x, y + pitch], [hm_x, y + 2 * pitch], w_pin);
        seg([hp_x, y + pitch], [hp_x, y + 2 * pitch], w_pin);
        pad([hm_x, y + 2 * pitch], PH); pad([hp_x, y + pitch], PH); pad([hp_x, y + 2 * pitch], PH);
    }
    pad([hp_x, cap_y], 2.6);

    // wire holes: a pad on a short stub to the pin of the same net
    for (v = vias) { pad(v[0], via_pad); seg(v[0], v[1], w_pin); }
}

// =====================================================================
module hole(p, d) { translate([p[0], p[1], -trace_h - 1]) cylinder(d = d, h = board_t + trace_h + 2); }
module all_holes() {
    for (n = [1 : 8]) { hole([xl, cy(n)], pin_d); hole([xr, cy(n)], pin_d); }
    for (y = concat([for (i = s_use) s_y[i]], [d_y])) for (x = [s_ax, s_vx, s_gx]) hole([x, y], pin_d);
    for (y = p_y) {
        for (x = [r1_x, r2_x]) hole([x, y], pin_d);
        for (dy = [-pitch, 0, pitch]) hole([q_x, y + dy], pin_d);
        for (x = [hm_x, hp_x], dy = [pitch, 2 * pitch]) hole([x, y + dy], pin_d);
    }
    hole([hp_x, cap_y], cap_d);
    hole([gnd_x, cap_y], cap_d);
    for (v = vias) hole(v[0], via_d);
    for (m = mounts) hole(m, mount_d);
}

module groove(pts, w = groove_w) {
    for (i = [0 : len(pts) - 2])
        hull() {
            translate([pts[i][0], pts[i][1], board_t - groove_d]) cylinder(d = w, h = groove_d + 1);
            translate([pts[i + 1][0], pts[i + 1][1], board_t - groove_d]) cylinder(d = w, h = groove_d + 1);
        }
}
module all_grooves() { for (g = grooves) groove(g); }

// ---------------- engraved "silkscreen" on the top ------------------------
module box(c, sz) { translate(c) difference() { square(sz + [silk_w, silk_w], center = true); square(sz - [silk_w, silk_w], center = true); } }
module txt(t, p, s, h = "center") {
    translate(p) text(t, size = s, halign = h, valign = "center", font = "Liberation Sans:style=Bold");
}

module silk() {
    // ESP32-C3 SuperMini outline (18 x 22.6) with the USB end
    c3c = [(xl + xr) / 2, (cy(1) + cy(8)) / 2 + 0.3];
    box(c3c, [18, 22.6]);
    box([c3c[0], c3c[1] + 10.2], [9, 3.2]);
    txt("ESP32-C3", [c3c[0], c3c[1] + 1.8], 2.1);
    txt("USB", [c3c[0], c3c[1] - 1.8], 1.8);

    // sensors
    for (i = s_use) {
        box([s_vx, s_y[i]], [7.62, 2.54]);
        txt(str(i + 1), [s_ax - 3.2, s_y[i]], 2.2);
    }
    txt("SOIL", [s_vx, 89.9], 1.7);

    // DHT11
    box([s_vx, d_y], [7.62, 2.54]);
    txt("AIR", [33.2, d_y], 1.7);
    txt("S", [s_ax, d_y + 2.7], 1.6);       // pin order, same for all sensor rows
    txt("+", [s_vx, d_y + 2.7], 1.8);
    txt("-", [s_gx, d_y + 2.7], 1.8);

    // pumps: resistor, transistor (flat face to the right), header, diode
    for (i = [0 : 4]) {
        y = p_y[i];
        box([(r1_x + r2_x) / 2, y], [5.0, 2.0]);
        translate([q_x, y]) difference() {
            intersection() { circle(d = 6.0); translate([-3, -4]) square([4.3, 8]); }
            intersection() { circle(d = 6.0 - 2 * silk_w); translate([-3, -4]) square([4.3 - silk_w, 8]); }
        }
        box([(hm_x + hp_x) / 2, y + pitch], [5.08, 2.54]);
        box([(hm_x + hp_x) / 2, y + 2 * pitch + 0.05], [4.6, 1.8]);
        translate([hp_x - 0.9, y + 2 * pitch + 0.05]) square([0.6, 1.8], center = true);
        if (i == mist_i) txt("MIST", [37.3, y - 0.7], 1.4);
        else txt(str(i + 1), [36.0, y - 0.6], 2.2);
    }
    txt("PUMP", [35.4, 59.7], 1.3);
    txt("+", [hp_x + 1.9, p_y[0] + pitch], 1.6);

    // capacitor
    translate([(hp_x + gnd_x) / 2, cap_y]) difference() { circle(d = 6.3); circle(d = 6.3 - 2 * silk_w); }
    txt("+", [hp_x - 2.6, cap_y + 2.4], 1.6);

    // title and rights
    txt("PLANT MONITOR v3", [35.3, 103.6], 1.6);
    txt("alatekka.com", [14.8, 4.4], 1.9);
    txt("© 2026  CC BY-NC-SA", [14.8, 1.9], 1.2);
}
module silk_cut() { translate([0, 0, board_t - silk_d]) linear_extrude(silk_d + 1) silk(); }

module rounded_board() {
    hull() for (x = [corner_r, board_w - corner_r], y = [corner_r, board_h - corner_r])
        translate([x, y, 0]) cylinder(r = corner_r, h = board_t);
}

module pcb() {
    difference() {
        union() { rounded_board(); traces(); }
        all_holes();
        all_grooves();
        silk_cut();
    }
}

if (PRINT) translate([board_w, 0, board_t]) rotate([0, 180, 0]) pcb();   // top face on the bed
else pcb();
