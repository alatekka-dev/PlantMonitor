// Plant Monitor — مراقب النباتات الذكي
// Copyright (c) 2026 على تكّة (alatekka.com). Licensed under CC BY-NC-SA 4.0.

// =====================================================================
//  Plant Monitor - 3D assembly of the copper-tape PCB (visual model)
//  Board geometry comes from plant_pcb.scad (keep it in the same folder).
//  The part positions below are copied from plant_pcb.scad - keep in sync.
//
//  step = 1 bare printed board
//         2 + copper tape on the traces
//         3 + resistors, diodes, capacitor
//         4 + transistors and all pin headers (incl. ESP32-C3 header strips)
//         5 + ESP32-C3 SuperMini, DHT11, plugged sensor cables, M3 screws
//  Part models are simplified but placed in their real holes.
// =====================================================================
use <plant_pcb.scad>

step = 5;
$fn = 28;

// ---- copied from plant_pcb.scad ----
board_t = 2.0; trace_h = 0.8; pitch = 2.54;
xl = 6.26; xr = xl + 15.24; y1 = 107.78;
function cy(n) = y1 - (n - 1) * pitch;
gnd_x = 45.75;
s_y = [84.32, 79.24, 74.16, 69.08, 64.0];
s_ax = 37.5; s_vx = s_ax + pitch; s_gx = s_ax + 2 * pitch;
d_y = 96.35;
p_y = [54, 43, 32, 21, 10];
r1_x = 21.0; r2_x = r1_x + 7.62;
q_x = 31.5; hm_x = 39.5; hp_x = hm_x + pitch; cap_y = 3.5;
mounts = [[3.5, 3.5], [26, 3.5], [3.2, 109.2], [44.8, 109.7]];
groove_a = [[xl, cy(8)], [xl, 87.3], [s_vx, 87.3], [s_vx, s_y[4]]];
groove_b = [[xr, cy(1)], [24, 106.5], [46.2, 106.5], [46.2, 59.6], [hp_x, 59.6], [hp_x, cap_y]];
groove_c = [[xl, cy(5)], [xl, d_y], [s_ax, d_y]];
// ------------------------------------

T = board_t + trace_h;            // top of the traces / copper
c_abs = "#ece6da"; c_cu = "#c8742c"; c_pin = "#d4af37"; c_blk = "#1c1c1c";
c_lead = "#b8b8b8";

// ---------------- board ----------------
// The engraved labels (M, 1-4, AIR, +) are drawn as a dark fill at the surface;
// a real 0.6 mm engraving shows as noise in OpenSCAD previews.
module etxt(t, p, sz) {
    color("#5a5348") translate([p[0], p[1], board_t]) linear_extrude(0.04)
        text(t, size = sz, halign = "center", valign = "center", font = "Liberation Sans:style=Bold");
}
module board() {
    color(c_abs) difference() {
        rounded_board();
        all_holes();
        groove(groove_a); groove(groove_b); groove(groove_c, 1.2);
    }
    color(step >= 2 ? c_cu : c_abs) difference() {
        translate([0, 0, board_t]) traces();
        all_holes();
    }
    names = ["M", "1", "2", "3", "4"];
    for (i = [0 : 4]) {
        etxt(names[i], [s_ax + pitch, s_y[i] - 2.55], 1.9);
        etxt(names[i], [36.2, p_y[i] - 0.1], 2.4);
    }
    etxt("+", [hp_x - 2.6, cap_y], 2.0);
    etxt("AIR", [s_vx, d_y - 2.55], 1.7);
}

// ---------------- generic parts ----------------
module lead(a, b, d = 0.55) {     // straight wire between two 3D points
    color(c_lead) hull() { translate(a) sphere(d = d, $fn = 8); translate(b) sphere(d = d, $fn = 8); }
}
// male pin header: pins at 2D points, plastic on the board, long end up
module header(pts, up = 6.0, below = 2.0) {
    for (p = pts) {
        color(c_blk) translate([p[0] - pitch / 2, p[1] - pitch / 2, T]) cube([pitch, pitch, 2.5]);
        color(c_pin) translate([p[0] - 0.32, p[1] - 0.32, -below]) cube([0.64, 0.64, T + below + 2.5 + up]);
    }
}
// female Dupont housing on top of a header row along X, with coloured wires
module dupont_x(cx, y, cols, wire_dx = 9) {
    n = len(cols); z0 = T + 2.5;
    color(c_blk) translate([cx - n * pitch / 2, y - pitch / 2, z0]) cube([n * pitch, pitch, 14]);
    for (i = [0 : n - 1]) {
        x = cx + (i - (n - 1) / 2) * pitch;
        color(cols[i]) {
            hull() { translate([x, y, z0 + 14]) sphere(d = 1.3, $fn = 10); translate([x, y, z0 + 19 + i * 1.6]) sphere(d = 1.3, $fn = 10); }
            hull() { translate([x, y, z0 + 19 + i * 1.6]) sphere(d = 1.3, $fn = 10); translate([x + wire_dx, y, z0 + 19 + i * 1.6]) sphere(d = 1.3, $fn = 10); }
        }
    }
}

// axial resistor between two holes on the same Y (470 R: yellow violet brown gold)
module resistor(x1, x2, y) {
    zc = T + 1.6; L = 6.3; d = 2.4; xm = (x1 + x2) / 2;
    lead([x1, y, -1.5], [x1, y, zc]); lead([x2, y, -1.5], [x2, y, zc]);
    lead([x1, y, zc], [x2, y, zc]);
    translate([xm - L / 2, y, zc]) rotate([0, 90, 0]) {
        color("#e2c99a") cylinder(d = d, h = L);
        for (b = [[0.9, "#f2c500"], [1.9, "#7b2fa8"], [2.9, "#7a4a1d"], [5.0, "#c9a227"]])
            color(b[1]) translate([0, 0, b[0]]) cylinder(d = d + 0.12, h = 0.6);
    }
}
// diode standing on the anode hole (left), cathode lead bent over to the + hole
module diode(y) {
    yy = y + 2 * pitch; zb = T + 0.8; L = 5.2; d = 2.7;
    lead([hm_x, yy, -1.5], [hm_x, yy, zb]);
    translate([hm_x, yy, zb]) {
        color(c_blk) cylinder(d = d, h = L);
        color("#d9d9d9") translate([0, 0, L - 1.1]) cylinder(d = d + 0.1, h = 0.8);   // stripe = cathode
    }
    lead([hm_x, yy, zb + L], [hm_x, yy, zb + L + 1.2]);
    lead([hm_x, yy, zb + L + 1.2], [hp_x, yy, zb + L + 1.2]);
    lead([hp_x, yy, zb + L + 1.2], [hp_x, yy, -1.5]);
}
// TO-92 NPN: legs C (top) B E (bottom) in a column along Y, flat face toward +X
module transistor(y) {
    zb = T + 3.0; H = 4.6; r = 2.4;
    for (dy = [-pitch, 0, pitch]) lead([q_x, y + dy, -1.5], [q_x, y + dy, zb], 0.45);
    color(c_blk) translate([q_x + 0.7, y, zb]) intersection() {
        cylinder(r = r, h = H, $fn = 40);
        translate([-r, -r, 0]) cube([r, 2 * r, H]);     // keeps the -X half: flat face at +X
    }
    color("#9a9a9a") translate([q_x + 0.71, y - 1.2, zb + 2.6]) cube([0.05, 2.4, 0.5]);   // marking on flat face
}
// 470 uF / 10 V electrolytic: + left (hp_x), - right (GND), stripe on the - side
module capacitor() {
    cx = (hp_x + gnd_x) / 2; D = 6.3; H = 11; zb = T + 0.6;
    lead([hp_x, cap_y, -1.5], [hp_x, cap_y, zb]); lead([gnd_x, cap_y, -1.5], [gnd_x, cap_y, zb]);
    translate([cx, cap_y, zb]) {
        color("#1f3f8f") difference() { cylinder(d = D, h = H, $fn = 48); translate([0, 0, H - 0.3]) cylinder(d = D - 1, h = 1, $fn = 48); }
        color("#cfd6e4") intersection() {                      // - stripe facing the GND (right) side
            translate([0, 0, 0.01]) cylinder(d = D + 0.1, h = H - 0.4, $fn = 48);
            translate([1.6, -1.6, 0]) cube([3, 3.2, H]);
        }
        color("#b0b0b0") translate([0, 0, H - 0.3]) cylinder(d = D - 1, h = 0.2, $fn = 48);
    }
}
module m3_screw(p) {
    color("#8d8d8d") {
        translate([p[0], p[1], board_t]) cylinder(d = 5.5, h = 2.2, $fn = 32);
        translate([p[0], p[1], -3]) cylinder(d = 2.9, h = 5, $fn = 16);
    }
    color("#555555") translate([p[0], p[1], board_t + 2.0]) difference() {
        cylinder(d = 2.6, h = 0.3, $fn = 6); cube([2.6, 0.6, 2], center = true);
    }
}

// ---------------- ESP32-C3 SuperMini (22.52 x 18 mm, USB-C at the top) ----------------
mod_w = 18; mod_l = 22.52; mod_x0 = (xl + xr) / 2 - mod_w / 2; mod_y1 = y1 + 2.0;  // top edge
module esp32c3() {
    zb = T + 2.5;          // sits on the header plastic
    translate([mod_x0, mod_y1 - mod_l, zb]) {
        color("#202833") cube([mod_w, mod_l, 1.0]);
        // castellated pads + pins
        for (n = [1 : 8]) for (x = [xl, xr]) {
            color(c_pin) translate([x - mod_x0, cy(n) - (mod_y1 - mod_l), 0.5]) cylinder(d = 1.6, h = 0.55, $fn = 16);
        }
        // USB-C receptacle at the top edge
        color("#c0c0c0") translate([mod_w / 2 - 4.5, mod_l - 6.2, 1.0]) cube([9.0, 7.0, 3.2]);
        color("#333333") translate([mod_w / 2 - 3.4, mod_l + 0.75, 1.6]) cube([6.8, 0.1, 2.0]);
        // ESP32-C3 chip, flash/LDO, ceramic antenna, BOOT/RST buttons, LED
        color("#111111") translate([mod_w / 2 - 2.5, 7.5, 1.0]) cube([5, 5, 0.9]);
        color("#2a2a2a") translate([3.0, 9.0, 1.0]) cube([2.2, 2.9, 1.0]);
        color("#e8e8e8") translate([mod_w / 2 - 3.0, 0.6, 1.0]) cube([6.0, 2.0, 1.0]);
        for (bx = [2.6, mod_w - 5.6]) color("#d8d8d8") translate([bx, mod_l - 10.5, 1.0]) {
            cube([3.0, 4.0, 1.4]); color("#333") translate([0.9, 1.4, 1.4]) cube([1.2, 1.2, 0.4]);
        }
        color("#ff3030") translate([mod_w / 2 - 0.5, 3.4, 1.0]) cube([1.0, 0.6, 0.4]);
    }
    for (n = [1 : 8]) for (x = [xl, xr])           // pin tips above the module
        color(c_pin) translate([x - 0.32, cy(n) - 0.32, zb + 1.0]) cube([0.64, 0.64, 1.5]);
}

// ---------------- DHT11 module plugged on the AIR header ----------------
module dht11() {
    z0 = T + 2.5 + 8.5;                      // on top of a short 3-pin female housing
    color(c_blk) translate([s_vx - 1.5 * pitch, d_y - pitch / 2, T + 2.5]) cube([3 * pitch, pitch, 8.5]);
    translate([s_vx - 6.25, d_y - 0.8, z0]) {
        color("#1b4fa8") cube([12.5, 1.6, 28]);                         // module PCB
        translate([0.25, -5.5, 6.5]) {                                  // sensor box with grille
            color("#5aa7e6") cube([12, 5.5, 15.5]);
            color("#1d4f80") for (i = [0 : 3], j = [0 : 4]) translate([1.4 + i * 2.6, -0.05, 1.6 + j * 2.8]) cube([1.6, 0.1, 1.6]);
        }
    }
}

// ---------------- assembly ----------------
module assembly() {
    board();
    if (step >= 3) {
        for (y = p_y) { resistor(r1_x, r2_x, y); diode(y); }
        capacitor();
    }
    if (step >= 4) {
        for (y = p_y) transistor(y);
        for (y = s_y) header([[s_ax, y], [s_vx, y], [s_gx, y]]);
        header([[s_ax, d_y], [s_vx, d_y], [s_gx, d_y]]);
        for (y = p_y) header([[hm_x, y + pitch], [hp_x, y + pitch]]);
        for (n = [1 : 8]) header([[xl, cy(n)], [xr, cy(n)]], 2.5, 3.0);   // C3 header strips
    }
    if (step >= 5) {
        esp32c3();
        dht11();
        for (y = s_y) dupont_x(s_vx, y, ["#f2c500", "#d62828", "#222222"]);
        for (m = mounts) m3_screw(m);
    }
}
assembly();
