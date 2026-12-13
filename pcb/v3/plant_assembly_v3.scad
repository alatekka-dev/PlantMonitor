// =====================================================================
//  Plant Monitor v3 - assembled board (visual model, both faces)
//  Uses plant_pcb_v3.scad from the same folder.
//  VIEW: "top" parts side, "bottom" copper/solder side
//  STEP: 1 bare board, 2 + copper, 3 + wires, 4 + all parts and solder
// =====================================================================
use <plant_pcb_v3.scad>

STEP = 4;
$fn = 28;

// ---- same numbers as plant_pcb_v2.scad ----
board_t = 1.4; trace_h = 0.6; pitch = 2.54; groove_d = 0.7; silk_d = 0.4;
xl = 6.26; xr = xl + 15.24; y1 = 107.78;
function cy(n) = y1 - (n - 1) * pitch;
gnd_x = 45.75;
s_y = [84.32, 79.24, 74.16, 69.08, 64.0];
s_use = [0, 1, 3, 4];
s_ax = 37.5; s_vx = s_ax + pitch; s_gx = s_ax + 2 * pitch;
d_y = 96.35;
p_y = [54, 43, 32, 21, 10];
r1_x = 21.0; r2_x = r1_x + 7.62;
q_x = 31.5; hm_x = 39.5; hp_x = hm_x + pitch; cap_y = 3.5;
mounts = [[3.5, 3.5], [26, 3.5], [3.2, 109.2], [44.8, 109.7]];
xv = xl - 2.4;
v_g21 = [xv, cy(8)]; v_vcc = [s_vx, 87.3]; v_g9 = [xv, cy(5)]; v_dht = [s_ax, 93.81];
v_5v = [xr, 110.2]; v_p1 = [hp_x, 61.2]; v_cap = [hp_x, 5.6];
function v_top(i) = [hp_x, p_y[i] + 0.1];
function v_low(i) = [hp_x, p_y[i] - 4.6];
vias = concat(
    [[v_g21, [xl, cy(8)]], [v_vcc, [s_vx, s_y[0]]], [v_g9, [xl, cy(5)]], [v_dht, [s_ax, d_y]],
     [v_5v, [xr, cy(1)]], [v_p1, [hp_x, p_y[0] + 2 * pitch]], [v_cap, [hp_x, cap_y]]],
    [for (i = [0 : 4]) [v_top(i), [hp_x, p_y[i] + pitch]]],
    [for (i = [0 : 3]) [v_low(i), [hp_x, p_y[i + 1] + 2 * pitch]]]);
wires = concat(   // [path, colour]
    [[[v_g21, [xv, 87.3], v_vcc], "#2a7de1"],
     [[v_g9, [xv, 93.81], v_dht], "#2fa84f"],
     [[v_5v, [24, 106.5], [46.4, 106.5], [46.4, 61.2], v_p1], "#d62828"],
     [[v_top(4), v_cap], "#d62828"]],
    [for (i = [0 : 3]) [[v_top(i), v_low(i)], "#d62828"]]);
// -------------------------------------------

T = board_t;                         // top surface: parts sit here
B = -trace_h;                        // copper surface underneath
c_abs = "#ece6da"; c_cu = "#c8742c"; c_pin = "#d4af37"; c_blk = "#1c1c1c";
c_lead = "#b8b8b8"; c_sol = "#c9ccd1"; c_silk = "#5f574b";

// ---------------- board ----------------
module board() {
    color(c_abs) difference() {
        rounded_board();
        all_holes(); all_grooves(); silk_cut();
    }
    // engraving shown as a dark floor so it reads in the render
    color(c_silk) translate([0, 0, T - silk_d + 0.02]) linear_extrude(0.05) silk();
    color(STEP >= 2 ? c_cu : c_abs) difference() { traces(); all_holes(); }
}

// ---------------- wires in the top grooves ----------------
module wire_path(pts, col) {
    z = T - groove_d + 0.3;
    color(col) {
        for (i = [0 : len(pts) - 2]) hull() { translate([pts[i][0], pts[i][1], z]) sphere(d = 0.55, $fn = 10); translate([pts[i + 1][0], pts[i + 1][1], z]) sphere(d = 0.55, $fn = 10); }
        for (p = [pts[0], pts[len(pts) - 1]]) hull() { translate([p[0], p[1], z]) sphere(d = 0.55, $fn = 10); translate([p[0], p[1], B - 0.1]) sphere(d = 0.55, $fn = 10); }
    }
}
// bare wire end under the board: from the hole to the pin, then solder
module wire_tail(v, p) {
    color("#d9d9d9") hull() { translate([v[0], v[1], B - 0.25]) sphere(d = 0.3, $fn = 8); translate([p[0], p[1], B - 0.25]) sphere(d = 0.3, $fn = 8); }
}

// ---------------- solder joint on the copper side ----------------
module joint(p, d = 2.0) {
    color(c_sol) translate([p[0], p[1], B]) mirror([0, 0, 1]) cylinder(d1 = d, d2 = 0.7, h = 0.9, $fn = 20);
}
module leg_end(p) { color(c_lead) translate([p[0] - 0.3, p[1] - 0.3, B - 1.1]) cube([0.6, 0.6, 1.1]); }

// ---------------- parts (top) ----------------
module lead(a, b, d = 0.55) { color(c_lead) hull() { translate(a) sphere(d = d, $fn = 8); translate(b) sphere(d = d, $fn = 8); } }
module header(pts, up = 6.0) {
    for (p = pts) {
        color(c_blk) translate([p[0] - pitch / 2, p[1] - pitch / 2, T]) cube([pitch, pitch, 2.5]);
        color(c_pin) translate([p[0] - 0.32, p[1] - 0.32, B - 1.0]) cube([0.64, 0.64, T - B + 1.0 + 2.5 + up]);
    }
}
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
module resistor(x1, x2, y) {
    zc = T + 1.6; L = 6.3; d = 2.4; xm = (x1 + x2) / 2;
    lead([x1, y, B - 1.0], [x1, y, zc]); lead([x2, y, B - 1.0], [x2, y, zc]);
    translate([xm - L / 2, y, zc]) rotate([0, 90, 0]) {
        color("#e2c99a") cylinder(d = d, h = L);
        for (b = [[0.9, "#f2c500"], [1.9, "#7b2fa8"], [2.9, "#7a4a1d"], [5.0, "#c9a227"]])
            color(b[1]) translate([0, 0, b[0]]) cylinder(d = d + 0.12, h = 0.6);
    }
    lead([x1, y, zc], [xm - L / 2, y, zc]); lead([xm + L / 2, y, zc], [x2, y, zc]);
}
module diode(y) {
    yy = y + 2 * pitch; zb = T + 0.8; L = 5.2; d = 2.7;
    lead([hm_x, yy, B - 1.0], [hm_x, yy, zb]);
    translate([hm_x, yy, zb]) {
        color(c_blk) cylinder(d = d, h = L);
        color("#d9d9d9") translate([0, 0, L - 1.1]) cylinder(d = d + 0.1, h = 0.8);
    }
    lead([hm_x, yy, zb + L], [hm_x, yy, zb + L + 1.2]);
    lead([hm_x, yy, zb + L + 1.2], [hp_x, yy, zb + L + 1.2]);
    lead([hp_x, yy, zb + L + 1.2], [hp_x, yy, B - 1.0]);
}
module transistor(y) {
    zb = T + 3.0; H = 4.6; r = 2.4;
    for (dy = [-pitch, 0, pitch]) lead([q_x, y + dy, B - 1.0], [q_x, y + dy, zb], 0.45);
    color(c_blk) translate([q_x + 0.7, y, zb]) intersection() {
        cylinder(r = r, h = H, $fn = 40);
        translate([-r, -r, 0]) cube([r, 2 * r, H]);
    }
}
module capacitor() {
    cx = (hp_x + gnd_x) / 2; D = 6.3; H = 11; zb = T + 0.6;
    lead([hp_x, cap_y, B - 1.0], [hp_x, cap_y, zb]); lead([gnd_x, cap_y, B - 1.0], [gnd_x, cap_y, zb]);
    translate([cx, cap_y, zb]) {
        color("#1f3f8f") cylinder(d = D, h = H, $fn = 48);
        color("#cfd6e4") intersection() { translate([0, 0, 0.01]) cylinder(d = D + 0.1, h = H - 0.4, $fn = 48); translate([1.6, -1.6, 0]) cube([3, 3.2, H]); }
        color("#b0b0b0") translate([0, 0, H - 0.01]) cylinder(d = D - 1, h = 0.2, $fn = 48);
    }
}
module m3_screw(p) {
    color("#8d8d8d") { translate([p[0], p[1], T]) cylinder(d = 5.5, h = 2.2, $fn = 32); translate([p[0], p[1], B - 3]) cylinder(d = 2.9, h = T - B + 3, $fn = 16); }
    color("#8d8d8d") translate([p[0], p[1], B - 3]) cylinder(d = 5.5, h = 2.2, $fn = 6);   // nut
}
mod_w = 18; mod_l = 22.52; mod_x0 = (xl + xr) / 2 - mod_w / 2; mod_y1 = y1 + 2.0;
module esp32c3() {
    zb = T + 2.5;
    translate([mod_x0, mod_y1 - mod_l, zb]) {
        color("#202833") cube([mod_w, mod_l, 1.0]);
        for (n = [1 : 8]) for (x = [xl, xr]) color(c_pin) translate([x - mod_x0, cy(n) - (mod_y1 - mod_l), 0.5]) cylinder(d = 1.6, h = 0.55, $fn = 16);
        color("#c0c0c0") translate([mod_w / 2 - 4.5, mod_l - 6.2, 1.0]) cube([9.0, 7.0, 3.2]);
        color("#111111") translate([mod_w / 2 - 2.5, 7.5, 1.0]) cube([5, 5, 0.9]);
        color("#e8e8e8") translate([mod_w / 2 - 3.0, 0.6, 1.0]) cube([6.0, 2.0, 1.0]);
        for (bx = [2.6, mod_w - 5.6]) color("#d8d8d8") translate([bx, mod_l - 10.5, 1.0]) cube([3.0, 4.0, 1.4]);
    }
}
module dht11() {
    z0 = T + 2.5 + 8.5;
    color(c_blk) translate([s_vx - 1.5 * pitch, d_y - pitch / 2, T + 2.5]) cube([3 * pitch, pitch, 8.5]);
    translate([s_vx - 6.25, d_y - 0.8, z0]) {
        color("#1b4fa8") cube([12.5, 1.6, 28]);
        translate([0.25, -5.5, 6.5]) color("#5aa7e6") cube([12, 5.5, 15.5]);
    }
}

// every pin that is soldered underneath
function all_pins() = concat(
    [for (n = [1 : 8]) [xl, cy(n)]], [for (n = [1 : 8]) [xr, cy(n)]],
    [for (y = concat([for (i = s_use) s_y[i]], [d_y])) for (x = [s_ax, s_vx, s_gx]) [x, y]],
    [for (y = p_y) for (p = [[r1_x, y], [r2_x, y], [q_x, y - pitch], [q_x, y], [q_x, y + pitch],
                             [hm_x, y + pitch], [hp_x, y + pitch], [hm_x, y + 2 * pitch], [hp_x, y + 2 * pitch]]) p],
    [[hp_x, cap_y], [gnd_x, cap_y]]);

module assembly() {
    board();
    if (STEP >= 3) for (w = wires) wire_path(w[0], w[1]);
    if (STEP >= 4) {
        for (y = p_y) { resistor(r1_x, r2_x, y); diode(y); transistor(y); header([[hm_x, y + pitch], [hp_x, y + pitch]]); }
        capacitor();
        for (i = s_use) header([[s_ax, s_y[i]], [s_vx, s_y[i]], [s_gx, s_y[i]]]);
        header([[s_ax, d_y], [s_vx, d_y], [s_gx, d_y]]);
        for (n = [1 : 8]) header([[xl, cy(n)], [xr, cy(n)]], 2.5);
        esp32c3();
        dht11();
        for (i = s_use) dupont_x(s_vx, s_y[i], ["#f2c500", "#d62828", "#222222"]);
        for (m = mounts) m3_screw(m);
        for (p = all_pins()) joint(p);
        for (v = vias) { wire_tail(v[0], v[1]); joint(v[0], 1.7); }
    }
}
assembly();
