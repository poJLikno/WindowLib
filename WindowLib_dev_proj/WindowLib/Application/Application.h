#ifndef WINDOWLIB_APPLICATION_H_
#define WINDOWLIB_APPLICATION_H_

struct Application
{
    /* Warning [if true]: VK_KEY's messages won't be delivered to main window */
    bool handle_dlg_msg = true;

    int Run();

    /*
    Return val:
    -1 => No message;
     0 => Final quit message has been received;
     1 => Window message has been handled;
     2 => Dialog message has been handled;
    */
    int HandleSingleMessage();
};

#endif /* WINDOWLIB_APPLICATION_H_ */
