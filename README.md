If you wish to run it without a microcontroller, use the link https://wokwi.com/projects/483857638313247745 for hardware accuracy or PC_version.exe for quick speed.
Just know that the link is much slower and for quick results on the same architecture you should use a real esp32.

The code is meant to be a simulation of a small 'country'.
It has 100 'citizens'.
Each citizen is 90 bytes in size and has 18 neurons with 1 hidden layer.
Good size for ESP32 boards as only 9KB RAM.
Can be scaled up to 1000 citizens if required. (90KB RAM)
This is my first attempt at using and training neural networks.
Inspired by microcontroland.
More features such as saved weights in flash coming soon.
Serial output to show the treasury and average values.
Changes to fear, happiness, and anger are caused by repression, and tax values.
The tax value is similar to VAT instead of income tax, it is added to the price of food.
The classes government and person are for the neural networks to make decisions.
age=101 is similar to death, you will see it when a rebellion is triggered or when food is 0.
Second working version. (more accurate due to scarcity)
Includes scarcity with a limited amount of money and food requiring production beforehand.
People cannot produce both wants and needs (opportunity cost).
Values have been tuned expect slow tick rate at the start due to random behavior but around 1-2 seconds per thousand ticks as you go past 50k ticks.
My tests show that over time the production hits the ceiling with feeling at content values without being utopian.

My results showed an average age hovering between 50 and 60, maximum production, a money supply with plenty of money (131k on my check), noone running for president, a tax rate of 20 and repression near 100, a happiness near 150 or 160, an anger and fear near 70, and a fluctuating treasury.

Feel free to read the code even without coding knowledge, hopefully the comments will allow you to get a proper understand of it.