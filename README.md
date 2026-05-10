# 🤖 My Line Follower Robot
This is an autonomous robot that follows a predefined path, a black line on a white surface. We have implemented PID control for smooth and accurate line tracking.

https://github.com/user-attachments/assets/3f2102e8-c62a-4d4f-b028-c2cba9c9217d


**⚙️ How It Works**

The robot continuously reads values from IR sensors to determine its position relative to the line. 
Based on this, it calculates an error value and applies PID control to adjust motor speeds dynamically, allowing it to stay on track smoothly without jerky movements.

**🛠️ Hardware Components that I have Used**
1. Microcontroller (Arduino Nano)
2. IR Sensor Array (5)
3. Motor Driver (L298N)
4. DC Motors (2)
5. Robot Chassis
6. Wheels and Castor Wheel
7. Battery Pack

🧠**PID Control**

PID is a control method used to correct a robot’s movement by minimizing error.
1. **P**-Proportional (responds to current error)
2. **I**-Integral (accounts for past error)
3. **D**-Derivative (predicts future error)

📈 **Future Improvements**
1. Add more sensors for better precision
2. Auto callibaration of sensors for threshold
3. Build a custom PCB for smoother and faster line follower. 
4. Implement automatic PID tuning
5. Integrate obstacle detection

⚠️ **Troubleshooting**
1. **Robot spinning in circles?** Your motor wires might be backward.
2. **Robot wobbles too much?** When implementing, tune the PID values accordingly.
3. **Robot ignores the line?** Check the "Threshold" value in the code.


This is the chassis:
<img width="605" height="406" alt="chassis" src="https://github.com/user-attachments/assets/afc927e6-0947-49c5-9c12-8b2875b6a2f4" />







