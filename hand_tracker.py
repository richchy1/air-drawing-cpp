import sys
import json
import mediapipe as mp
import numpy as np
import struct


mp_hands = mp.solutions.hands

hands = mp_hands.Hands(
    static_image_mode=False,
    max_num_hands=1,
    min_detection_confidence=0.7,
    min_tracking_confidence=0.5
)

def read_frame():
    header = sys.stdin.buffer.read(12)
    if len(header) < 12:
        return None

    w, h, c = struct.unpack('III', header)

    size = w * h * c
    data = sys.stdin.buffer.read(size)
    if len(data) < size:
        return None

    frame = np.frombuffer(data, dtype=np.uint8).reshape((h, w, c))
    return frame


while True:
    frame = read_frame()
    if frame is None:
        break


    rgb = frame[:, :, ::-1]
    rgb = np.ascontiguousarray(rgb, dtype=np.uint8)


    result = hands.process(rgb)


    if result.multi_hand_landmarks:
        lm = result.multi_hand_landmarks[0].landmark

        points = [
            {
                "x": int(p.x * frame.shape[1]),
                "y": int(p.y * frame.shape[0])
            }
            for p in lm
        ]

        out = json.dumps(points)
    else:
        out = "[]"


    encoded = out.encode()

    sys.stdout.buffer.write(struct.pack('I', len(encoded)))
    sys.stdout.buffer.write(encoded)
    sys.stdout.buffer.flush()