import cv2
import numpy as np
import threading
import time
import requests
import tensorflow.lite as tflite

# Replace with your NodeMCU's IP address and server's URL
IOT_DEVICE_IP = "192.168.43.204"
SERVER_UPDATE_URL = "/update"  # Change to your actual server endpoint

# Global variable for waste classification result and prediction trigger flag
predicted_label = "Detecting..."
trigger_prediction = False

def send_to_iot(command):
    """Send command (e.g., *B, *N, *O) to the NodeMCU."""
    url = f"http://{IOT_DEVICE_IP}/update"
    try:
        response = requests.get(url, params={"status": command}, timeout=2)
        print(f"Sent command {command} to IoT, Response: {response.text}")
    except requests.RequestException:
        print("⚠️ IoT Device not reachable.")

def update_server(status):
    """
    Update the server with the classification status.
    This function sends a GET request to your server with the waste status.
    """
    try:
        response = requests.get(SERVER_UPDATE_URL, params={"waste_status": status}, timeout=2)
        print(f"Server updated with status '{status}': {response.text}")
    except requests.RequestException:
        print("⚠️ Server not reachable.")

def read_from_iot():
    """
    Continuously poll the NodeMCU for updates.
    Only when the response is '*U', set the trigger for running a prediction.
    """
    global trigger_prediction
    url = f"http://{IOT_DEVICE_IP}/status"  # Endpoint to read status from NodeMCU
    while True:
        try:
            response = requests.get(url, timeout=2)
            node_response = response.text.strip()
            print(f"Read from IoT: {node_response}")
            # When the NodeMCU sends "*U", set the flag to trigger a prediction
            if node_response == "*U":
                print("Trigger received: *U")
                trigger_prediction = True
        except requests.RequestException:
            print("⚠️ Unable to read from IoT Device.")
        
        time.sleep(2)  # Poll every 2 seconds

# Load TensorFlow Lite model
interpreter = tflite.Interpreter(model_path="waste_classification.tflite")
interpreter.allocate_tensors()

# Get input and output details
input_details = interpreter.get_input_details()
output_details = interpreter.get_output_details()
input_shape = input_details[0]['shape']

# Define class labels and threshold
CLASS_LABELS = ['Biodegradable', 'Non-Biodegradable']
THRESHOLD = 0.7  # Confidence threshold

# IP camera stream
ip_camera_url = "http://100.100.39.34:8080/video"
cap = cv2.VideoCapture(ip_camera_url)

# Bounding box parameters (centered box)
frame_width = int(cap.get(3))
frame_height = int(cap.get(4))
box_size = 400
box_x1 = (frame_width - box_size) // 2
box_y1 = (frame_height - box_size) // 2
box_x2 = box_x1 + box_size
box_y2 = box_y1 + box_size

def classify_waste(frame):
    global predicted_label
    # Resize and normalize image for the model
    img = cv2.resize(frame, (input_shape[1], input_shape[2]))
    img = img.astype(np.float32) / 255.0
    img = np.expand_dims(img, axis=0)
    
    interpreter.set_tensor(input_details[0]['index'], img)
    interpreter.invoke()
    predictions = interpreter.get_tensor(output_details[0]['index'])
    
    class_index = np.argmax(predictions)
    confidence = predictions[0][class_index]
    
    # Decide command based on prediction confidence and label
    if confidence < THRESHOLD:
        predicted_label = "No Object"
        send_to_iot("*O")
    else:
        time.sleep(2)
        predicted_label = CLASS_LABELS[class_index]
        if predicted_label == 'Biodegradable':
            send_to_iot("*B")
        else:
            send_to_iot("*N")
    
    # Optionally, you can update your server with the new classification here.
    # For example:
    # update_server(predicted_label)

# Start a separate thread to continuously read from the NodeMCU
threading.Thread(target=read_from_iot, daemon=True).start()

while True:
    ret, frame = cap.read()
    if not ret:
        print("Failed to grab frame")
        break

    # Always draw the bounding box and display the current label
    cv2.rectangle(frame, (box_x1, box_y1), (box_x2, box_y2), (0, 255, 0), 2)
    cv2.putText(frame, predicted_label, (10, 50),
                cv2.FONT_HERSHEY_SIMPLEX, 1, (0, 255, 0), 2)

    # If the trigger flag is set, perform waste classification on the ROI
    if trigger_prediction:
        roi = frame[box_y1:box_y2, box_x1:box_x2]
        # Run classification in a separate thread so the video stream is not blocked
        threading.Thread(target=classify_waste, args=(roi.copy(),), daemon=True).start()
        # Reset the trigger flag so that classification only happens once per *U command
        trigger_prediction = False

    cv2.imshow('Waste Classification', frame)
    
    # Exit if 'q' key is pressed
    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

cap.release()
cv2.destroyAllWindows()
