# Rocky

<p align="center">
  <img src="https://my-website-1p4.pages.dev/projects/rocky/rocky-01.jpeg" alt="Rocky v1 assembled" width="420">
  <img src="https://my-website-1p4.pages.dev/projects/rocky/rocky-02.jpeg" alt="Rocky v1 detail" width="420">
</p>

3D-printed 12-DOF quadruped. A ROS 2 pipeline on a Jetson Orin Nano generates a trot gait, solves leg IK and streams servo angles over serial to two microcontrollers. Legged counterpart to [Jeff](https://github.com/jannestiefel/jeff).

Built with Chris. Status: v1 assembled and walks straight. On hold.

## Repository

| Path | Contents |
|---|---|
| [`ros2_ws/src/rocky/`](ros2_ws/src/rocky) | ROS 2 (ament_python) package: 4 nodes + launch file |
| [`firmware/esp32_servo_test/`](firmware/esp32_servo_test) | ESP32 servo bring-up sketch (`ESP32Servo`) |
| [`cad/`](cad) | STEP parts: body base, thigh, shank, joint casing (left/right) |

## Hardware

| Subsystem | Parts |
|---|---|
| Structure | 3D-printed body and legs |
| Actuation | 12 servos, 3 per leg: hip yaw, hip pitch (thigh), knee |
| Leg geometry | Thigh L1 = 108 mm, shank L2 = 135 mm |
| Compute | NVIDIA Jetson Orin Nano (in body) |
| Servo control | v1: 2× Arduino Uno, front (`/dev/ttyACM0`) and rear (`/dev/ttyACM2`), 6 angles per board, 4 servos driven per board in v1. ESP32 planned |
| Power | Onboard 12 V battery for the Jetson |

## Software

```
/velocity_cmd ─▶ gait_controller ─/foot_positions─▶ inverse_kinematics ─/raw_joint_commands─▶ angle_mapper ─/real_joint_commands─▶ serial_bridge ─▶ 2× MCU
  (Twist)          50 Hz, [x,z]×4                     [yaw,hip,knee]×4 (deg)                    servo deg 0–180                   50 Hz CSV
```

| Node | Function |
|---|---|
| `gait_controller` | Subscribes `geometry_msgs/Twist` on `/velocity_cmd`. Trot gait at 50 Hz: diagonal pairs (RF+LH, LF+RH) 180° out of phase. Gait frequency = 1.5 × `linear.x`. Stance: linear foot sweep. Swing: half-sine lift. Neutral pose when \|v\| < 0.01 m/s |
| `inverse_kinematics` | Planar 2-link IK per leg (sagittal plane), law of cosines. Reach clamped to [0.02, L1+L2−0.02] m. Hip yaw not solved |
| `angle_mapper` | Per-servo linear map `angle × factor + offset` (mounting direction and zero offset), clamped to servo limits. Yaw channels mapped to 0 in v1 |
| `serial_bridge` | Splits 12 angles into front/rear sets, sends `a1,…,a6\n` as integer degrees at 115200 baud, 50 Hz |

Gait parameters (`gait_controller.py`):

| Parameter | Value |
|---|---|
| Nominal foot height `z0` | −0.18 m |
| Foot x-offset `x0` | −0.02 m |
| Step length | 0.08 m |
| Step height | 0.04 m |
| Update period | 0.02 s |

### Run

```bash
cd ros2_ws && colcon build --symlink-install && source install/setup.bash
ros2 launch rocky robot.launch.py
ros2 topic pub /velocity_cmd geometry_msgs/Twist "{linear: {x: 0.2}}"
```

## Known issues (v1)

| Area | Issue | Planned fix |
|---|---|---|
| Power | Battery is 12 V, servos need 5–7 V; no buck converter in v1. Hip-yaw servos unpowered, 8 of 12 driven | 12 V → 5 V buck converter |
| Kinematics | Planar IK only, yaw fixed: forward walking only, no turning or lateral motion | 3-DOF IK with hip yaw |
| Control | Open loop: no IMU, no foot contact sensing, no balance correction | IMU feedback |
| Servo control | 2× Uno, two serial ports | Single ESP32 |
| Mechanics | Feet too thin, stance too narrow, legs flex under load | CAD revision and reprint |

## Roadmap

- Power and mechanical revision (v2)
- Hip yaw → turning and lateral gaits
- On-board YOLO on the Jetson: walk to a requested person or object

## Stack

ROS 2 · Python · Arduino / ESP32 · Jetson Orin Nano · 3D printing
