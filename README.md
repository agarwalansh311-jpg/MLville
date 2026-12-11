The code is meant to be a simulation of a small 'country'.
It has 100 'citizens'.
Each citizen is 84 bytes in size and has 17 neurons.
Good size for ESP32 boards as only 8.4KB RAM.
This is my first attempt at using and training neural networks.
Inspired by microcontroland.
More features such as comments coming soon.
Serial output to show the treasury and average values.
Changes to fear, happiness, and anger are caused by money, repression, and tax values
The tax value is similar to VAT instead of income tax, it is added to the price of food.
The classes government and person are for the neural networks to make decisions
age=101 is similar to death, you will see it when a rebellion is triggered or when food is 0.
