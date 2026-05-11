# import cv2, mediapipe as mp, serial, time

# ser = serial.Serial('/dev/cu.usbmodem11203', 9600, timeout=0.1)
# time.sleep(2)

# cap = cv2.VideoCapture(0)
# cap.set(3, 1280); cap.set(4, 720)

# hands_mp = mp.solutions.hands.Hands(max_num_hands=1, min_detection_confidence=0.7)
# draw = mp.solutions.drawing_utils

# # def remap(val, in_lo, in_hi, out_lo=0, out_hi=180):
# #     val = max(in_lo, min(in_hi, val))
# #     return int((val - in_lo) * (out_hi - out_lo) / (in_hi - in_lo) + out_lo)

# def remap(val, in_lo, in_hi, out_lo=0, out_hi=180):
#     in_min = min(in_lo, in_hi)
#     in_max = max(in_lo, in_hi)
#     val = max(in_min, min(in_max, val))
#     return int((val - in_lo) * (out_hi - out_lo) / (in_hi - in_lo) + out_lo)

# prev = [90]*6

# while True:
#     ok, frame = cap.read()
#     if not ok: break
#     frame = cv2.flip(frame, 1)
#     h, w = frame.shape[:2]

#     res = hands_mp.process(cv2.cvtColor(frame, cv2.COLOR_BGR2RGB))

#     if res.multi_hand_landmarks:
#         lm = res.multi_hand_landmarks[0].landmark
#         draw.draw_landmarks(frame, res.multi_hand_landmarks[0],
#                             mp.solutions.hands.HAND_CONNECTIONS)

#         px = lambda i: int(lm[i].x * w)
#         py = lambda i: int(lm[i].y * h)
#         # print(f"index Y raw: {py(8)}  mapped: {remap(py(8), h, 0)}")

#         # Servo 1 (P1.2) — base:     palm X position
#         s1 = remap(px(0), 0, w)
#         # Servo 2 (P2.5) — shoulder: index finger Y
#         s2 = remap(py(8), h, 0)
#         # Servo 3 (P1.4) — elbow:    middle finger Y
#         s3 = remap(py(12), h, 0)
#         # Servo 4 (P1.5) — wrist:    ring finger Y
#         s4 = remap(py(16), h, 0)
#         # Servo 5 (P2.0) — joint 5:  pinky Y
#         s5 = remap(py(20), h, 0)
#         # Servo 6 (P2.4) — gripper:  thumb tip vs thumb base X
#         s6 = remap(px(4), px(2)-80, px(2)+80)

#         angles = [s1, s2, s3, s4, s5, s6]

#         # only send if something changed, reduces noise
#         if angles != prev:
#             cmd = '{},{},{},{},{},{}\n'.format(*angles)
#             ser.write(cmd.encode())
#             prev = angles

#         # overlay current angles on screen
#         labels = ['Base','Shoulder','Elbow','Wrist','Joint5','Gripper']
#         for i, (label, ang) in enumerate(zip(labels, angles)):
#             cv2.putText(frame, f'{label}: {ang}',
#                         (10, 30 + i*25), cv2.FONT_HERSHEY_SIMPLEX,
#                         0.6, (0,255,0), 2)

#     cv2.imshow('Hand Control', frame)
#     if cv2.waitKey(1) & 0xFF == ord('q'):
#         break

# cap.release()
# cv2.destroyAllWindows()
# ser.write(b'90,90,90,90,90,90\n')  # center all servos before closing
# time.sleep(0.5)
# ser.close()




# import cv2, serial, time
# import mediapipe as mp

# ser = serial.Serial('/dev/cu.usbmodem11203', 9600, timeout=0.1)
# time.sleep(2)

# cap = cv2.VideoCapture(0)
# cap.set(3, 1280); cap.set(4, 720)

# hands_mp = mp.solutions.hands.Hands(max_num_hands=1, min_detection_confidence=0.7)
# draw = mp.solutions.drawing_utils

# def remap(val, in_lo, in_hi, out_lo=0, out_hi=180):
#     in_min = min(in_lo, in_hi)
#     in_max = max(in_lo, in_hi)
#     val = max(in_min, min(in_max, val))
#     return int((val - in_lo) * (out_hi - out_lo) / (in_hi - in_lo) + out_lo)

# def smooth(new, old, alpha=0.3):
#     return int(alpha * new + (1 - alpha) * old)

# N = 6
# prev = [90] * N

# while True:
#     ok, frame = cap.read()
#     if not ok: break
#     frame = cv2.flip(frame, 1)
#     h, w = frame.shape[:2]

#     res = hands_mp.process(cv2.cvtColor(frame, cv2.COLOR_BGR2RGB))

#     if res.multi_hand_landmarks:
#         lm = res.multi_hand_landmarks[0].landmark
#         draw.draw_landmarks(frame, res.multi_hand_landmarks[0],
#                             mp.solutions.hands.HAND_CONNECTIONS)

#         px = lambda i: int(lm[i].x * w)
#         py = lambda i: int(lm[i].y * h)

#         s1 = remap(px(0), 0, w)
#         s2 = remap(py(8),  430, 220)
#         s3 = remap(py(12), 430, 220)
#         s4 = remap(py(16), 430, 220)
#         s5 = remap(py(20), 430, 220)
#         s6 = remap(px(4), px(2)-80, px(2)+80)

#         angles_raw = [s1, s2, s3, s4, s5, s6]
#         angles = [smooth(angles_raw[i], prev[i]) for i in range(N)]

#         if angles != prev:
#             cmd = '{},{},{},{},{},{}\n'.format(*angles)
#             ser.write(cmd.encode())
#             prev = angles

#         labels = ['Base','Shoulder','Elbow','Wrist','Joint5','Gripper']
#         for i, (label, ang) in enumerate(zip(labels, angles)):
#             cv2.putText(frame, f'{label}: {ang}',
#                         (10, 30 + i*25), cv2.FONT_HERSHEY_SIMPLEX,
#                         0.6, (0,255,0), 2)

#     cv2.imshow('Hand Control', frame)
#     if cv2.waitKey(1) & 0xFF == ord('q'):
#         break

# cap.release()
# cv2.destroyAllWindows()
# ser.write(b'70,70,70,70,80\n')
# time.sleep(0.5)
# ser.close()




# safer i think 
import cv2, serial, time
import mediapipe as mp

ser = serial.Serial('/dev/cu.usbmodem11203', 9600, timeout=0.1)
time.sleep(2)

cap = cv2.VideoCapture(0)
cap.set(3, 1280)
cap.set(4, 720)

hands_mp = mp.solutions.hands.Hands(max_num_hands=1, min_detection_confidence=0.7)
draw = mp.solutions.drawing_utils


RANGES = [
    (20, 120),   # Base
    (20, 130),   # Shoulder
    (20, 130),   # Elbow
    (20, 130),   # Wrist
    (20, 130),   # Joint5
    (20, 80)    # Gripper
]

def remap_range(val, in_lo, in_hi, out_lo, out_hi):
    in_min = min(in_lo, in_hi)
    in_max = max(in_lo, in_hi)
    val = max(in_min, min(in_max, val))
    return int((val - in_lo) * (out_hi - out_lo) / (in_hi - in_lo) + out_lo)

# smoother control (lower alpha = smoother but slower)
def smooth(new, old, alpha=0.15):
    return int(alpha * new + (1 - alpha) * old)

N = 6
prev = [90] * N

while True:
    ok, frame = cap.read()
    if not ok:
        break

    frame = cv2.flip(frame, 1)
    h, w = frame.shape[:2]

    res = hands_mp.process(cv2.cvtColor(frame, cv2.COLOR_BGR2RGB))

    if res.multi_hand_landmarks:
        lm = res.multi_hand_landmarks[0].landmark
        draw.draw_landmarks(frame, res.multi_hand_landmarks[0],
                            mp.solutions.hands.HAND_CONNECTIONS)

        px = lambda i: int(lm[i].x * w)
        py = lambda i: int(lm[i].y * h)

        
        s1 = remap_range(px(0), 0, w, *RANGES[0])
        s2 = remap_range(py(8),  430, 220, *RANGES[1])
        # s3 = remap_range(py(12), 430, 220, *RANGES[2])
        s3 = remap_range(py(12), 430, 220, RANGES[2][1], RANGES[2][0])
        s4 = remap_range(py(16), 430, 220, *RANGES[3])
        s5 = remap_range(py(20), 430, 220, *RANGES[4])
        s6 = remap_range(px(4), px(2)-80, px(2)+80, RANGES[5][1], RANGES[5][0])

        angles_raw = [s1, s2, s3, s4, s5, s6]
        angles = [smooth(angles_raw[i], prev[i]) for i in range(N)]

        if angles != prev:
            cmd = '{},{},{},{},{},{}\n'.format(*angles)
            ser.write(cmd.encode())
            prev = angles

        labels = ['Base','Shoulder','Elbow','Wrist','Joint5','Gripper']
        for i, (label, ang) in enumerate(zip(labels, angles)):
            cv2.putText(frame, f'{label}: {ang}',
                        (10, 30 + i*25),
                        cv2.FONT_HERSHEY_SIMPLEX,
                        0.6, (0,255,0), 2)

    cv2.imshow('Hand Control', frame)

    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

cap.release()
cv2.destroyAllWindows()

# reset arm to neutral before exit
ser.write(b'92,125,20,50,20,50\n')
time.sleep(0.5)
ser.close()