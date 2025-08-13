import pygame
import serial
import time

print("Connecting to Arduino...")
arduino = serial.Serial('COM7', 9600)
time.sleep(2)
print("Connected!")


pygame.init()
pygame.joystick.init()


joystick = pygame.joystick.Joystick(0)
joystick.init()
last_angle = None
print("Xbox One Controller Ready!")

while True:
    pygame.event.pump()
    if joystick.get_button(0):  # A button
        print("Sending: grab")
        arduino.write(b'grab\n')
        time.sleep(0.5)
    elif joystick.get_button(1):  # B button
        print("Sending: release")
        arduino.write(b'release\n')
        time.sleep(0.5)
    elif joystick.get_button(3):  # Y button
        print("Sending: flipoff")
        arduino.write(b'flipoff\n')
        time.sleep(0.5)

    time.sleep(.2)
    
    axis_x = joystick.get_axis(0)
    angle = int((axis_x + 1) * 90)

    if last_angle is None or abs(angle - last_angle) >= 5:
        print(f"Sent angle: {angle}")
        arduino.write(f'{angle}\n'.encode())
        last_angle = angle
        
    time.sleep(0.1)
