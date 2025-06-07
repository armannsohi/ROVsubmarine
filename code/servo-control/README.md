To run the demo or any of the programs using pigpio, the pigpio library must be installed first. Quick note, if the pigpio daemon is running it should be killed (sudo killall pigpiod) before make install and restarted afterwards (sudo pigpiod).

# Download and Install Latest Version
'wget https://github.com/joan2937/pigpio/archive/master.zip
unzip master.zip
cd pigpio-master
make
sudo make install'

# Compile and Run
To run the following C programs within this directory, simply do:
'gcc -Wall -pthread -o foobar foobar.c -lpigpio -lrt
sudo ./foobar'

# To start the pigpio daemon
sudo pigpiod

# To stop the pigpio daemon
sudo killall pigpiod

# Github
git clone https://github.com/joan2937/pigpio