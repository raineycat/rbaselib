# RBaseLib

> You really shouldn't use this. Like, at all.
> This is purely for my benefit

This is a bunch of assorted C++20 classes I like to carry around projects. 
Most of the code here was created as a result of copy and pasting these files to the next thing and adding in whatever I needed at the time.

The main things I created it for are the I/O abstractions (modeled after the BinaryReader/BinaryWriter from C#) and the assertion thing (I like it more than cassert).

If you must use this, I usually just add it as a submodule and call `add_subdirectory`. Have fun!
