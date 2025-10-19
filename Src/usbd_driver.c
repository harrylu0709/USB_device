#include "usbd_driver.h"

#if 1
void initialize_gpio_pins()
{
#if 1
    //Enable clock for GPIOB
    //SET_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOBEN);
	SET_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOAEN);

    MODIFY_REG(GPIOA->AFR[1], 
        (GPIO_AFRH_AFSEL11 | GPIO_AFRH_AFSEL12), 
        (_VAL2FLD(GPIO_AFRH_AFSEL11, 0xC) | _VAL2FLD(GPIO_AFRH_AFSEL12, 0xC))
    );

    MODIFY_REG(GPIOA->AFR[1], 
        (GPIO_AFRH_AFSEL11 | GPIO_AFRH_AFSEL12), 
        (_VAL2FLD(GPIO_AFRH_AFSEL11, 2) | _VAL2FLD(GPIO_AFRH_AFSEL12, 2))
    );

    // MODIFY_REG(GPIOA->MODER, 
    //     GPIO_MODER_MODER9 , 
    //     _VAL2FLD(GPIO_MODER_MODER9, 0)
    // );

    // // MODIFY_REG(GPIOA->OTYPER, 
    // //     GPIO_OTYPER_OT_9 , 
    // //     _VAL2FLD(GPIO_OTYPER_OT_9, 0)
    // // );
	// WRITE_REG(GPIOA->OTYPER, (0<<9));

#else
    __HAL_RCC_GPIOA_CLK_ENABLE();
    USB_FS.pGPIOx = VBUS_FS_GPIO_Port;
    USB_FS.GPIO_PinConfig.GPIO_PinNumber = VBUS_FS_Pin;
    USB_FS.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
    USB_FS.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    USB_FS.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    
    GPIO_Init(&USB_FS);

    USB_FS.GPIO_PinConfig.GPIO_PinNumber = OTG_FS_ID_Pin;
    USB_FS.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
    USB_FS.GPIO_PinConfig.GPIO_PinAltFunMode = GPIO_AF10_OTG_FS;
    USB_FS.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    USB_FS.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    USB_FS.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_LOW;
    GPIO_Init(&USB_FS);

    USB_FS.GPIO_PinConfig.GPIO_PinNumber = OTG_FS_DM_Pin;
    GPIO_Init(&USB_FS);

    USB_FS.GPIO_PinConfig.GPIO_PinNumber = OTG_FS_DP_Pin;
    GPIO_Init(&USB_FS);

    __HAL_RCC_USB_OTG_FS_CLK_ENABLE();
#endif
}



void initialize_core()
{
    //Enable clock for USB core
    //SET_BIT(RCC->AHB1ENR, RCC_AHB1ENR_OTGHSEN);
	SET_BIT(RCC->AHB2ENR, RCC_AHB2ENR_OTGFSEN);
    //Configure the USB core to run in device mode, and to use the embedded full-speed PHY
    /* For bit6 0: USB 2.0 high-speed ULPI PHY, 1:USB 1.1 full-speed serial transceiver */
	/* 0x40002440 */
    MODIFY_REG(USB_OTG_FS->GUSBCFG, 
        (USB_OTG_GUSBCFG_FDMOD | USB_OTG_GUSBCFG_PHYSEL | USB_OTG_GUSBCFG_TRDT), 
        (USB_OTG_GUSBCFG_FDMOD | USB_OTG_GUSBCFG_PHYSEL | _VAL2FLD(USB_OTG_GUSBCFG_TRDT, 0x09))
    );

    //Configure the device to run in full speed mode 0x200003
    MODIFY_REG(USB_OTG_FS_DEVICE->DCFG, 
        USB_OTG_DCFG_DSPD, 
        _VAL2FLD(USB_OTG_DCFG_DSPD, 0x03)
    );

    //Enable VBUS sensing device, 0x90000
    SET_BIT(USB_OTG_FS->GCCFG, USB_OTG_GCCFG_VBUSBSEN);

    //Unmask the main USB core interrupts 0x80043818
    SET_BIT(USB_OTG_FS->GINTMSK, 
        (USB_OTG_GINTMSK_USBRST | USB_OTG_GINTMSK_ENUMDNEM | USB_OTG_GINTMSK_SOFM | 
        USB_OTG_GINTMSK_USBSUSPM | USB_OTG_GINTMSK_WUIM | USB_OTG_GINTMSK_IEPINT | USB_OTG_GINTMSK_RXFLVLM));

    //Clear all pending core interrupts 0x4001020
    WRITE_REG(USB_OTG_FS->GINTSTS, 0xFFFFFFFFF);

    // Unmask USB global interrupt 0x1
    SET_BIT(USB_OTG_FS->GAHBCFG, USB_OTG_GAHBCFG_GINT);
}

void connect()
{
    // Power the transceivers on, 0x90000, 0: power down active
    SET_BIT(USB_OTG_FS->GCCFG, _VAL2FLD(USB_OTG_GCCFG_PWRDWN,1));

    //Connect the device to the bus, 0
    CLEAR_BIT(USB_OTG_FS_DEVICE->DCTL, USB_OTG_DCTL_SDIS);
}

void disconnect()
{
    //Disconnect the device to the bus
    SET_BIT(USB_OTG_FS_DEVICE->DCTL, USB_OTG_DCTL_SDIS);

    // Power the transceivers off
    CLEAR_BIT(USB_OTG_FS->GCCFG, USB_OTG_GCCFG_PWRDWN);
}
#else
void initialize_gpio_pins()
{
	// Enables the clock for GPIOB.
	SET_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOBEN);

	// Sets alternate function 12 for: PB14 (-), and PB15 (+).
	MODIFY_REG(GPIOB->AFR[1],
		GPIO_AFRH_AFSEL14 | GPIO_AFRH_AFSEL15,
		_VAL2FLD(GPIO_AFRH_AFSEL14, 0xC) | _VAL2FLD(GPIO_AFRH_AFSEL15, 0xC)
	);

	// Configures USB pins (in GPIOB) to work in alternate function mode.
	MODIFY_REG(GPIOB->MODER,
		GPIO_MODER_MODER14 | GPIO_MODER_MODER15,
		_VAL2FLD(GPIO_MODER_MODER14, 2) | _VAL2FLD(GPIO_MODER_MODER15, 2)
	);
}

void initialize_core()
{
	// Enables the clock for USB core.
	SET_BIT(RCC->AHB1ENR, RCC_AHB1ENR_OTGHSEN);

	// Configures the USB core to run in device mode, and to use the embedded full-speed PHY.
	MODIFY_REG(USB_OTG_HS->GUSBCFG,
		USB_OTG_GUSBCFG_FDMOD | USB_OTG_GUSBCFG_PHYSEL | USB_OTG_GUSBCFG_TRDT,
		USB_OTG_GUSBCFG_FDMOD | USB_OTG_GUSBCFG_PHYSEL | _VAL2FLD(USB_OTG_GUSBCFG_TRDT, 0x09)
	);

	// Configures the device to run in full speed mode.
	MODIFY_REG(USB_OTG_HS_DEVICE->DCFG,
		USB_OTG_DCFG_DSPD,
		_VAL2FLD(USB_OTG_DCFG_DSPD, 0x03)
	);

	// Enables VBUS sensing device.
	SET_BIT(USB_OTG_HS->GCCFG, USB_OTG_GCCFG_VBUSBSEN);

	// Unmasks the main USB core interrupts.
	SET_BIT(USB_OTG_HS->GINTMSK,
		USB_OTG_GINTMSK_USBRST | USB_OTG_GINTMSK_ENUMDNEM | USB_OTG_GINTMSK_SOFM |
		USB_OTG_GINTMSK_USBSUSPM | USB_OTG_GINTMSK_WUIM | USB_OTG_GINTMSK_IEPINT |
		USB_OTG_GINTSTS_OEPINT | USB_OTG_GINTMSK_RXFLVLM
	);

	// Clears all pending core interrupts.
	WRITE_REG(USB_OTG_HS->GINTSTS, 0xFFFFFFFF);

	// Unmasks USB global interrupt.
	SET_BIT(USB_OTG_HS->GAHBCFG, USB_OTG_GAHBCFG_GINT);
}

void connect()
{
	// Powers the transceivers on.
    SET_BIT(USB_OTG_HS->GCCFG, USB_OTG_GCCFG_PWRDWN);

	// Connects the device to the bus.
    CLEAR_BIT(USB_OTG_HS_DEVICE->DCTL, USB_OTG_DCTL_SDIS);
}

/** \brief Disconnects the USB device from the bus.
 */
void disconnect()
{
	// Disconnects the device from the bus.
	SET_BIT(USB_OTG_HS_DEVICE->DCTL, USB_OTG_DCTL_SDIS);

	// Powers the transceivers off.
	CLEAR_BIT(USB_OTG_HS->GCCFG, USB_OTG_GCCFG_PWRDWN);
}

#endif