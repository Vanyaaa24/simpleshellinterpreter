Name: Vanya Singla
Course:  CSC360
Assignment: p1 - Simple Shell Implementation

Executable: ssi
Compilation: make
Features implemented:
1. Foreground Commands:
    Commands entered without bg or & run in the Foreground
    Examples: ls, pwd, date, ls -alh, Ctrl-c(TO SHOW PROMPT AGAIN)
2. Changing directories
    cd<dir> changes to the mentioned directory
    cd /tmp &cd /usr/bin works expecteddly
    cd ~ go to home directory
    Ctrl-d exits the Shell
3. Background execution
    bglist prints all running background jpb with PID and Commands
    Background job automatically terminates when end and print message and forgeound runs concurrently
    Finished jobs are not listed in bglist
4. Signal Hnadling
    Ctrl +C(SIGINT) is handled by the shell to prevnet termination
    Child process recieve defalt signal handliing
5. Output redirection for background jobs   
    Background jobs output is redirected to output file
    
