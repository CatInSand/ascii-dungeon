# ascii-dungeon
A simple game for the Windows and Linux terminal

# History
This game started as a project to learn more about the Arch Linux terminal. I developed it on an old laptop and an Arch installation without a desktop, libraries or other tools except nano, gcc and cmake. It didn't take long for this to get very frustrating. Making large changes to your codebase using nano is a nightmare and I couldn't read more than a single page of errors from gcc, so I decided to continue development on my main computer which runs on Windows. The main focus is making the game work on Linux, thus the Windows input implementation isn't very clean.

Developing this game has been a lot of fun. I've wanted an excuse to learn more about Linux for a while and this project was that excuse. By far the hardest part was programming keyboard input from scratch. I found many different ways to get input, but all of them were quick and dirty, c-style implementations. I briefly considered doing input purely with std::cin, but that would've greatly restricted the type of game I could make, so I went for the more complex continuous input. After finding out that reading input events blocks the current thread on Linux, I had to add multithreading. Luckily I have done multithreading before, because otherwise I wouldn't have been able to get to the clean solution that I have now. The only problem now is that you can press and release a key in between frames, causing the input to only count as a key-up event.

# AI
No AI was used in the development of this project!!!
