int main()
{
u8 m,h1,h,a,d,mn,y,s;
u16 lres,pres,pvout,lvout,tres;
float avg,tvout,temp;
u32 i,sum;

lcd_init();
adc_init();
i2c_init();
spi0_init();

//time and date setting
i2c_byte_write_frame(0XD0,0X2,0X71);
i2c_byte_write_frame(0XD0,0X1,0X59);
i2c_byte_write_frame(0XD0,0X0,0X55);
i2c_byte_write_frame(0XD0,0X4,0X16);
i2c_byte_write_frame(0XD0,0X5,0X07);
i2c_byte_write_frame(0XD0,0X6,0X24);


 
 while(1)
 {
 //reading the time date month year
 h=i2c_byte_read_frame(0XD0,0X2);
m=i2c_byte_read_frame(0XD0,0X1);
s=i2c_byte_read_frame(0XD0,0X0);
d=i2c_byte_read_frame(0XD0,0X4);
mn=i2c_byte_read_frame(0XD0,0X5);
y=i2c_byte_read_frame(0XD0,0X6);



h1=h&0x1f;

lcd_cmd(0x80);
lcd_data((h1/0x10)+48);
lcd_data((h1%0x10)+48);
lcd_data(':');
lcd_data((m/0x10)+48);
lcd_data((m%0x10)+48);

lcd_data(':');
lcd_data((s/0x10)+48);
lcd_data((s%0x10)+48);

a=((h>>5)&1);

if(a==1)
{
lcd_string("PM");
}
else if(a==0)
{
lcd_string("AM");
}

lcd_data((d/0x10)+48);
lcd_data((d%0x10)+48);
lcd_data('/');
lcd_data((mn/0x10)+48);
lcd_data((mn%0x10)+48);
lcd_data('/');
lcd_data((y/0x10)+48);
lcd_data((y%0x10)+48);

lcd_cmd(0xc0);
/* ldr*/
lres=MCP3204_read(2);
lvout=(lres*5)/4095;
lcd_string("L:");
switch(lvout)
{
case 4:lcd_integer(0);lcd_string("% ");break;
case 3:lcd_integer(25);lcd_string("% ");break;
case 2:lcd_integer(50);lcd_string("% ");break;
case 1:lcd_integer(75);lcd_string("% ");break;
case 0:lcd_integer(100);lcd_string("% ");break;
}

/*
lcd_string("LDR:");
lres=MCP3204_read(3);
lvout(float)(4095-lres)/4059)*100;
lcd_integer(lvout);
lcd_string("%");
*/
  /* temperature*/

  for(i=0,sum=0;i<10;i++)
  {
  tres=adc_read(1);
  tvout=(tres*3.3)/1023;
  temp=(tvout-0.5)/0.01;
  sum=sum+temp;
  }

avg=sum/10;
lcd_string("T:");
lcd_integer(avg);
lcd_string("C ");
  //pot
pres=adc_read(2);
pvout=(pres*3.3)/1023;

lcd_string("P: ");
lcd_integer(pvout);
lcd_string("v ");

delay_ms(1000);
}
}
