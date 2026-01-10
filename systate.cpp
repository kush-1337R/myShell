#include<termios.h>
#include<unistd.h>
#include<sys/ioctl.h>
termios orig_termios;
void enableRaw(){
    tcgetattr(STDIN_FILENO, &orig_termios);
      struct termios raw = orig_termios;
      raw.c_lflag &= ~(ICANON | ECHO|ISIG); 
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}
void disableRaw() {
    
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
}
int get_term_width(){
    winsize w;
    ioctl(STDOUT_FILENO,TIOCGWINSZ,&w);
    return w.ws_col;


}