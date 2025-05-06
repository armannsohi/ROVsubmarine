import RPi.GPIO as GPIO
import time


GPIO.setmode(GPIO.BOARD)

TRIG = 4
ECHO = 18

pulse_end = 0
pulse_start = 0

# def write_num(num):
#    with open("sensor.txt", "w") as file:
#       file.write(str(num))

# def get_dist():
#     dt = pulse_start - pulse_end
#     dist = 1 * dt + 0
#     return dist

def main():
   GPIO.setup(TRIG,GPIO.OUT)
   GPIO.setup(ECHO,GPIO.IN)

   GPIO.output(TRIG, False)
   while True:
            GPIO.output(TRIG, True)
            time.sleep(0.00001)
            GPIO.output(TRIG, False)
            print("im hereh fuyck ")

            # while GPIO.input(ECHO) == 0:
            #    pulse_start = time.time()
            #    print(pulse_start)

            # print("fall")   

            # while GPIO.input(ECHO)==1:
            #    pulse_end = time.time()
            #    print(str(pulse_end)  + "\n")
               
            #    # dist = get_dist()
            #    # print(dist)
            #    # write_num( dist )
            # print("rise")
#            pulse_duration = pulse_end - pulse_start

 #           distance = pulse_duration * 17150

  #          distance = round(distance+1.15, 2)

   #         if distance<=400 and distance>=5:
    #           print("distance:",distance,"cm")

main()
