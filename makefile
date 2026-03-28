TARGET = soundboard.exe

$(TARGET): include/miniaudio.h main.c
	gcc main.c -o $(TARGET)

clean:
	del /q $(TARGET)