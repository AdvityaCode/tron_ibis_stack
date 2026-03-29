#!/usr/bin/env python3
"""
TRON IBIS Operator GUI — Crest Robotics
Publishes robot commands and virtual joystick twist.
Displays the current OPSM state received from the opsm node.

Topics published:
  /tron_ibis/state_cmd   (std_msgs/String)     — websocket commands
  /tron_ibis/joy/cmd_vel (geometry_msgs/Twist) — movement

Topics subscribed:
  /tron_ibis/opsm/state  (std_msgs/String)     — current OPSM state
"""

import math
import os
import threading
import tkinter as tk
from tkinter import PhotoImage

import rclpy
from geometry_msgs.msg import Twist
from rclpy.node import Node
from std_msgs.msg import String

# ── Brand colours ────────────────────────────────────────────────────────────
BLACK       = "#0d0d0d"
DARK        = "#171717"
PANEL       = "#1f1f1f"
CARD        = "#272727"
BORDER      = "#2e2e2e"
YELLOW      = "#F5C518"
YELLOW_DIM  = "#b38d10"
WHITE       = "#f0f0f0"
GREY        = "#888888"
LIGHT_GREY  = "#b0b0b0"
RED         = "#e63946"
GREEN       = "#2dc653"
TEAL        = "#4ecdc4"
PURPLE      = "#7b2fbe"

# Colour per OPSM state
STATE_COLOUR = {
    "START_UP":       YELLOW,
    "STAND_IDLE":     GREEN,
    "SIT":            GREY,
    "TELEOP_WALK":    TEAL,
    "TELEOP_MAP":     TEAL,
    "AUTONOMOUS_NAV": PURPLE,
    "ARM_CONTROL":    "#f77f00",
    "FAULT_HOLD":     RED,
    "ERROR_SHUTDOWN": RED,
    "CLEAN_SHUTDOWN": GREY,
}



# ── ROS2 Node ────────────────────────────────────────────────────────────────

class TronIbisNode(Node):
    def __init__(self):
        super().__init__("tron_ibis_gui")

        self._cmd_pub = self.create_publisher(
            String, "/tron_ibis/state_cmd", 10)
        self._opsm_pub = self.create_publisher(
            String, "/tron_ibis/opsm/request_state", 10)
        self._twist_pub = self.create_publisher(
            Twist, "/tron_ibis/joy/cmd_vel", 10)

        self._opsm_sub = self.create_subscription(
            String, "/tron_ibis/opsm/state", self._on_state, 10)

        # Callback set by GUI after construction
        self.on_state_change = None

        self.get_logger().info("TRON IBIS GUI node started")

    # ── Publishers ───────────────────────────────────────────────────────────

    def send_command(self, command: str) -> None:
        msg = String()
        msg.data = command
        self._cmd_pub.publish(msg)
        self._opsm_pub.publish(msg)
        self.get_logger().info(f"cmd → {command}")

    def send_twist(self, lx: float = 0.0, ly: float = 0.0,
                   az: float = 0.0) -> None:
        twist = Twist()
        twist.linear.x = lx
        twist.linear.y = ly
        twist.angular.z = az
        self._twist_pub.publish(twist)

    def _on_state(self, msg: String) -> None:
        if self.on_state_change:
            self.on_state_change(msg.data)


# ── Virtual Joystick Widget ───────────────────────────────────────────────────

class JoystickWidget(tk.Canvas):
    """Click-and-drag virtual joystick.  Calls on_change(x, y) in ±1 range."""

    PAD = 12   # margin between puck edge and ring edge

    def __init__(self, parent, on_change, size: int = 200, **kwargs):
        super().__init__(
            parent, width=size, height=size,
            bg=PANEL, highlightthickness=0, **kwargs)

        self.size      = size
        self.cx        = size // 2
        self.cy        = size // 2
        self.ring_r    = size // 2 - 6
        self.puck_r    = 20
        self.on_change = on_change

        self._pressed  = False
        self._px       = self.cx
        self._py       = self.cy

        self._draw()

        self.bind("<ButtonPress-1>",   self._press)
        self.bind("<B1-Motion>",       self._drag)
        self.bind("<ButtonRelease-1>", self._release)

    # ── Drawing ──────────────────────────────────────────────────────────────

    def _draw(self):
        self.delete("all")
        cx, cy, rr, pr = self.cx, self.cy, self.ring_r, self.puck_r

        # Outer ring fill
        self.create_oval(
            cx - rr, cy - rr, cx + rr, cy + rr,
            fill=CARD, outline=YELLOW if self._pressed else BORDER, width=2)

        # Faint crosshairs
        self.create_line(cx, cy - rr + 8, cx, cy + rr - 8,
                         fill=BORDER, width=1)
        self.create_line(cx - rr + 8, cy, cx + rr - 8, cy,
                         fill=BORDER, width=1)

        # Centre dot
        self.create_oval(cx - 3, cy - 3, cx + 3, cy + 3,
                         fill=BORDER, outline="")

        # Puck
        px, py = self._px, self._py
        puck_fill    = YELLOW      if self._pressed else "#3a3a3a"
        puck_outline = WHITE       if self._pressed else BORDER
        self.create_oval(
            px - pr, py - pr, px + pr, py + pr,
            fill=puck_fill, outline=puck_outline, width=2)

        # Label inside puck when idle
        if not self._pressed:
            self.create_text(px, py, text="drag", fill=GREY,
                             font=("Helvetica", 8))

    # ── Interaction ──────────────────────────────────────────────────────────

    def _constrain(self, x: float, y: float):
        dx, dy = x - self.cx, y - self.cy
        dist = math.hypot(dx, dy)
        max_dist = self.ring_r - self.puck_r - self.PAD
        if dist > max_dist and dist > 0:
            scale = max_dist / dist
            dx, dy = dx * scale, dy * scale
        return self.cx + dx, self.cy + dy

    def _normalise(self, px: float, py: float):
        max_dist = self.ring_r - self.puck_r - self.PAD
        if max_dist == 0:
            return 0.0, 0.0
        nx = (px - self.cx) / max_dist
        ny = -(py - self.cy) / max_dist   # flip Y so up = positive forward
        return nx, ny

    def _press(self, event):
        self._pressed = True
        self._update(event.x, event.y)

    def _drag(self, event):
        if self._pressed:
            self._update(event.x, event.y)

    def _release(self, _event):
        self._pressed = False
        self._px, self._py = self.cx, self.cy
        self._draw()
        self.on_change(0.0, 0.0)

    def _update(self, x: float, y: float):
        self._px, self._py = self._constrain(x, y)
        nx, ny = self._normalise(self._px, self._py)
        self._draw()
        self.on_change(nx, ny)


# ── Main Application Window ───────────────────────────────────────────────────

class TronIbisApp:
    WINDOW_W = 900
    WINDOW_H = 530

    def __init__(self, node: TronIbisNode):
        self.node = node
        self.node.on_state_change = self._on_state_change

        self.root = tk.Tk()
        self.root.title("TRON IBIS — Crest Robotics")
        self.root.configure(bg=BLACK)
        self.root.resizable(False, False)
        self.root.geometry(f"{self.WINDOW_W}x{self.WINDOW_H}")

        self._build()

    # ── Layout ───────────────────────────────────────────────────────────────

    def _build(self):
        self._build_header()
        tk.Frame(self.root, bg=BORDER, height=1).pack(fill=tk.X)
        body = tk.Frame(self.root, bg=DARK)
        body.pack(fill=tk.BOTH, expand=True)
        self._build_left(body)
        tk.Frame(body, bg=BORDER, width=1).pack(side=tk.LEFT, fill=tk.Y)
        self._build_right(body)
        self._build_statusbar()

    # ── Header ───────────────────────────────────────────────────────────────

    def _build_header(self):
        hdr = tk.Frame(self.root, bg=BLACK, pady=10)
        hdr.pack(fill=tk.X)

        # ── Logo ─────────────────────────────────────────────────────────────
        try:
            from ament_index_python.packages import get_package_share_directory
            logo_path = os.path.join(
                get_package_share_directory("tron_ibis_gui"),
                "images", "crest_logo.png")
        except Exception:
            # Fallback: look relative to this file (useful during development)
            logo_path = os.path.join(
                os.path.dirname(__file__), "..", "..", "images", "crest_logo.png")

        self._logo_img = PhotoImage(file=logo_path)
        tk.Label(hdr, image=self._logo_img, bg=BLACK).pack(
            side=tk.LEFT, padx=(18, 0))

        # Divider
        tk.Label(hdr, text="│",
                 bg=BLACK, fg=BORDER,
                 font=("Helvetica", 20)).pack(side=tk.LEFT, padx=18)

        tk.Label(hdr, text="IBIS  CONTROL",
                 bg=BLACK, fg=WHITE,
                 font=("Helvetica", 14, "bold")).pack(side=tk.LEFT)

        # ── Nav buttons (right-aligned) ───────────────────────────────────
        nav_buttons = [
            ("ARM CONTROL",    "arm_control"),
            ("AUTONOMOUS NAV", "autonomous"),
        ]
        for label, cmd in nav_buttons:
            tk.Button(
                hdr, text=label,
                bg=BLACK, fg=GREY,
                activebackground=CARD, activeforeground=LIGHT_GREY,
                font=("Helvetica", 9), bd=0,
                padx=14, pady=6,
                relief=tk.FLAT, cursor="hand2",
                highlightthickness=1, highlightbackground=BORDER,
                command=lambda c=cmd: self.node.send_command(c),
            ).pack(side=tk.RIGHT, padx=(0, 10))

    # ── Left panel — OPSM state display (read-only) ──────────────────────────

    def _build_left(self, parent):
        panel = tk.Frame(parent, bg=PANEL, width=210)
        panel.pack(side=tk.LEFT, fill=tk.Y)
        panel.pack_propagate(False)

        tk.Frame(panel, bg=BORDER, height=1).pack(fill=tk.X, pady=18, padx=16)

        tk.Label(panel, text="OPSM STATE",
                 bg=PANEL, fg=GREY,
                 font=("Helvetica", 8, "bold")).pack()

        self._state_name_lbl = tk.Label(
            panel, text="—",
            bg=PANEL, fg=GREY,
            font=("Helvetica", 11, "bold"),
            wraplength=180, justify=tk.CENTER, pady=8)
        self._state_name_lbl.pack()

    # ── Right panel — commands + joystick ────────────────────────────────────

    def _build_right(self, parent):
        panel = tk.Frame(parent, bg=DARK, padx=22, pady=18)
        panel.pack(side=tk.LEFT, fill=tk.BOTH, expand=True)

        # ── Primary commands ─────────────────────────────────────────────────
        tk.Label(panel, text="ROBOT COMMANDS",
                 bg=DARK, fg=GREY,
                 font=("Helvetica", 8, "bold")).pack(anchor=tk.W)

        cmd_row = tk.Frame(panel, bg=DARK, pady=10)
        cmd_row.pack(fill=tk.X)

        primary = [
            ("STAND", "stand", YELLOW, BLACK),
            ("WALK",  "walk",  YELLOW, BLACK),
            ("SIT",   "sit",   CARD,   WHITE),
            ("STOP",  "stop",  RED,    WHITE),
        ]
        for label, cmd, bg, fg in primary:
            tk.Button(
                cmd_row, text=label,
                bg=bg, fg=fg,
                activebackground=YELLOW, activeforeground=BLACK,
                font=("Helvetica", 11, "bold"),
                bd=0, padx=16, pady=11, cursor="hand2",
                command=lambda c=cmd: self.node.send_command(c)
            ).pack(side=tk.LEFT, padx=(0, 8))

        sec_row = tk.Frame(panel, bg=DARK)
        sec_row.pack(fill=tk.X)

        for label, cmd in [("HEIGHT +", "height_increase"), ("HEIGHT −", "height_decrease")]:
            tk.Button(
                sec_row, text=label,
                bg=CARD, fg=LIGHT_GREY,
                activebackground="#333333", activeforeground=WHITE,
                font=("Helvetica", 9), bd=0,
                padx=12, pady=7, cursor="hand2",
                command=lambda c=cmd: self.node.send_command(c)
            ).pack(side=tk.LEFT, padx=(0, 6))

        # ── Lights row ───────────────────────────────────────────────────────
        tk.Label(panel, text="LIGHTS",
                 bg=DARK, fg=GREY,
                 font=("Helvetica", 8, "bold")).pack(anchor=tk.W, pady=(10, 4))

        light_row = tk.Frame(panel, bg=DARK)
        light_row.pack(fill=tk.X)

        # (label, command, button-bg, button-fg)
        light_colours = [
            ("WHITE",  "light_white",  "#f0f0f0", "#111111"),
            ("YELLOW", "light_yellow", "#F5C518", "#111111"),
            ("RED",    "light_red",    "#e63946", "#f0f0f0"),
            ("GREEN",  "light_green",  "#2dc653", "#111111"),
            ("BLUE",   "light_blue",   "#4361ee", "#f0f0f0"),
            ("CYAN",   "light_cyan",   "#4ecdc4", "#111111"),
            ("PURPLE", "light_purple", "#7b2fbe", "#f0f0f0"),
        ]
        for label, cmd, bg, fg in light_colours:
            tk.Button(
                light_row, text=label,
                bg=bg, fg=fg,
                activebackground=bg, activeforeground=fg,
                font=("Helvetica", 8, "bold"), bd=0,
                padx=8, pady=6, cursor="hand2",
                command=lambda c=cmd: self.node.send_command(c)
            ).pack(side=tk.LEFT, padx=(0, 4))

        tk.Frame(panel, bg=BORDER, height=1).pack(fill=tk.X, pady=16)

        # ── Joystick section ─────────────────────────────────────────────────
        joy_hdr = tk.Frame(panel, bg=DARK)
        joy_hdr.pack(fill=tk.X, pady=(0, 10))

        tk.Label(joy_hdr, text="JOYSTICK CONTROL",
                 bg=DARK, fg=GREY,
                 font=("Helvetica", 8, "bold")).pack(side=tk.LEFT)

        joy_body = tk.Frame(panel, bg=DARK)
        joy_body.pack(fill=tk.X)

        # Virtual joystick pad
        self._joystick = JoystickWidget(
            joy_body, self._on_joy_change, size=195)
        self._joystick.pack(side=tk.LEFT)

        # Rotate buttons
        rot_panel = tk.Frame(joy_body, bg=DARK, padx=18)
        rot_panel.pack(side=tk.LEFT, fill=tk.Y, pady=(10, 0))

        tk.Label(rot_panel, text="ROTATE",
                 bg=DARK, fg=GREY,
                 font=("Helvetica", 8, "bold")).pack(pady=(8, 10))

        for label, az in [("↺  LEFT", 0.5), ("↻  RIGHT", -0.5)]:
            btn = tk.Button(
                rot_panel, text=label,
                bg=CARD, fg=WHITE,
                activebackground=YELLOW, activeforeground=BLACK,
                font=("Helvetica", 10), bd=0,
                padx=14, pady=10, cursor="hand2")
            btn.pack(pady=4)
            btn.bind("<ButtonPress-1>",
                     lambda e, z=az: self.node.send_twist(az=z))
            btn.bind("<ButtonRelease-1>",
                     lambda e: self.node.send_twist())

    # ── Status bar ───────────────────────────────────────────────────────────

    def _build_statusbar(self):
        bar = tk.Frame(self.root, bg="#111111", pady=5)
        bar.pack(fill=tk.X, side=tk.BOTTOM)
        self._status_lbl = tk.Label(
            bar, text="Ready",
            bg="#111111", fg=GREY,
            font=("Helvetica", 9), padx=16)
        self._status_lbl.pack(side=tk.LEFT)

    # ── Callbacks ────────────────────────────────────────────────────────────

    def _on_joy_change(self, x: float, y: float):
        # x = strafe (left/right), y = forward/backward — send directly like rotate buttons
        self.node.send_twist(lx=y * 0.3, ly=x * 0.3)

    def _on_state_change(self, state: str):
        """Called from ROS thread — schedule update on Tk main thread."""
        self.root.after(0, self._apply_state, state)

    def _apply_state(self, state: str):
        colour = STATE_COLOUR.get(state, GREY)
        self._state_name_lbl.config(
            text=state.replace("_", " "), fg=colour)
        self._set_status(f"State: {state}")

    def _set_status(self, text: str):
        self._status_lbl.config(text=text)

    # ── Run ──────────────────────────────────────────────────────────────────

    def run(self):
        self.root.mainloop()


# ── Entry point ───────────────────────────────────────────────────────────────

def main(args=None):
    rclpy.init(args=args)
    node = TronIbisNode()

    # Spin ROS2 in a background thread so Tk can own the main thread
    ros_thread = threading.Thread(
        target=rclpy.spin, args=(node,), daemon=True)
    ros_thread.start()

    app = TronIbisApp(node)
    try:
        app.run()
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == "__main__":
    main()
