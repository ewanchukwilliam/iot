# ESP-WROOM-32 Documentation
```
https://iotcrazy.com/esp-wroom-32
```

# ESPIF Documentation
```
https://docs.espressif.com/projects/esp-idf/en/stable/esp32/get-started/linux-macos-start-project.html
```

# SPEAKER
```
https://manuals.plus/ae/1005008392295953
```

# Amplifier
```
https://www.amazon.ca/Amplifier-MAX98357A-Accessories-Replacement-Compatible/dp/B0HJW128D7?dib=eyJ2IjoiMSJ9.M53e5suQVoOryK0gHMKL4vsGjA9b_l6YcHEHsIzT1_tDbyiXphQ6-smoKKfR378mxbK5FeN1wKzEQOcKNLWiajGAsHUkkTbXeY3H5WLEIKYBiN1TMCEob-xaTa5tlXaqDPM28ZLh6jvp6UexQt5TEFzaimyt_fGEZgefrQ9__1kN2Y0gTrozWAFBCvzOgTqMtEQbZ7gkM9diJ4kg-3CUCfv81VzZKlq22qawusbmV_-Bs5qq9s-nibRhuidq5uTOS4ee70804T73R0Oi5xIZm8JNSY09n3WYpsBG-TZjonc.e0vRaYVMMjVhFXZCdpK2ckZebq5Qz69A0VuQU9ZwyVA&dib_tag=se&keywords=max98357a&qid=1796595677&sr=8-6
```

# Flash and monitor via usb port. 
``` bash
idf.py -p /dev/ttyUSB0 flash monitor 
# make sure this is run in the terminal first. source "/home/williamewanchukthinkpad/.espressif/tools/activate_idf_v6.1.1.sh"
```

# esp idf ide configurations
```
https://github.com/Aietes/esp32.nvim
```

# plan
enable sleep until wake on ADC1 low power consumption. do a voltage threshold for a photoresistor. then test sending a request to a url on the server first test localhost. 

# Working right now
reads via gpio 36 adc0 on the ./esp-wroom-32-small.png pinout. 
writes serial output to the console. correclty reads up to 2 volts tested. 
