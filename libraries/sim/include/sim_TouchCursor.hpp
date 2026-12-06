#ifndef LIBNTR_SIM_TOUCH_CURSOR_HPP
#define LIBNTR_SIM_TOUCH_CURSOR_HPP

namespace SIM {

class TouchCursor {
 public:
  TouchCursor();
  ~TouchCursor();

  inline int GetX() { return mX; }
  inline int GetY() { return mY; }

  void DeltaX(int x);
  void DeltaY(int y);
 
  void Init();
  void Draw();

  int mX = 0;
  int mY = 0;
};

TouchCursor& GetTouchCursor();

}

#endif