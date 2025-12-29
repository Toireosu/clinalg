# clinalg
## Simple linear algebra in C99

### Description
A small C99 project implementing some common linear algebra functions. 
The project has a game oriented lean, mostly implementing functions that could be used for game development purposes. 

### Should I use this?
Short answer, probably not. It is free to use for anyone, in any project of any size but there are no guarantees that It will work well. That said it can be used for learning, experimentation, small hobby games (?) or for further development.

### Features
* Vectors
* Matrices
* Quaternions (auto-normalized for use in rotations)
* No external dependencies.
* No dynamic memory utilized.
* Bonus: From scratch cos, sin, tan and atan functions, utilizing precomputed tables and mathematical approximations.

### Notes
For Vectors and Matrices the error handling is explicit. Status code is returned and value is given by reference. Because the Quaternions are auto-normalized (i.e. normalized after each function call) I've decided to return default values where errors would've occured. 

### API
Each type has constructors associated with them to hinder the risk of creating types which are unusable.
```c
// la_vector.h
la_vector_t la_vector_create(float x, float y, float z);

// la_matrix.h
la_matrix_t la_matrix_identity();
la_matrix_t la_matrix_translation(const la_vector_t vec);
la_matrix_t la_matrix_rotation(const la_quaternion_t q);
la_matrix_t la_matrix_scale(const la_vector_t scale);
la_matrix_t la_matrix_perspective(
    float fov, 
    float aspect, 
    float near, 
    float far
);
la_matrix_t la_matrix_orthographic(
    float left, 
    float right, 
    float bottom, 
    float top, 
    float near, 
    float far
);

// la_quaternion.h
la_quaternion_t la_quaternion_identity();
la_quaternion_t la_quaternion_axis_angle(const la_vector_t axis, float rotation);
la_quaternion_t la_quaternion_euler(float pitch, float yaw, float roll);
```
Each type also has different arithemtic, comparison, and conversion functions which should be easy to use by viewing their respective headers.

## Post-mortem
During this project I had to make a plethora of different design decision, some which I regret, but all that I've learnt from. Now that I'm done I wish that I would've made a it more math centric and less revolving around usefulness in game development. I think it would be better if I would have jsut mad a matrix and vector math library; ignored any typing i.e. a matrix would just be float array where user would pass in its dimensions. Furthermore the quaternion math could then be simplified and we could more easily support vectors of different sizes.  

### Goal
This project was made in order to train my C skills both in using c naming standards, using idiomatic coding solutions and getting a feel for what C is usefull for. Furthermore I wanted to get a greater grasp on video game mathematics and have something to show of on github. I also wanted to practice test driven development and the art of making a good github project.

For this project I used the following resources:
* https://www.lucavall.in/blog/how-to-structure-c-projects-my-experience-best-practices
* https://www.doc.ic.ac.uk/lab/cplus/cstyle.html#N103FD
* https://roadmap.sh/game-developer
 