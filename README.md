# NekoWatch

At the core of this setup is the PIC24 is running a DOG128 LCD.  It is coded to use the RTC through a 32.768 kHz crystal, or using the internal oscillator, and keep time like a clock.  You can change the time through options.  It also sleeps after a certain amount of inactivity or if you press the sleep button.  You can wake it up again by pressing the sleep button.  It has been tested to run on 2x AA batteries in series (providing about 3.0V).

The 32.768 kHz crystal runs at about 38% the speed it should because I lack the right through-hole capacitors.  Otherwise using the internal clock is fairly accurate for a simple project like this.

It also functions like a virtual pet using the Neko98 images, with small additions for feeding.  Neko has status values for tired, hungry, and bored, and does appropriate actions according to what values Neko has currently.  You can feed and play with Neko.  Likewise you can flip the screen so that you can use it on your left or right hand as a wrist watch.  

It has UART capability as well, for whatever purpose.

This is an unfinished project, and will remain so.  Just a mention: I hate using breadboards!!!

<img src="NekoWatch-Picture1.jpg"><br>
<img src="NekoWatch-Picture2.jpg"><br>

