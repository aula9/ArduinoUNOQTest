#include <Arduino_LED_Matrix.h>
#include <Arduino_RouterBridge.h>

Arduino_LED_Matrix matrix;
uint8_t frame[104] = {0}; // مصفوفة فارغة (كل شيء مغلق)

// هذه هي الدالة التي سيتم استدعاؤها من بايثون
void draw_point(int x, int y) {
    // 1. إطفاء جميع المصابيح
    for (int i = 0; i < 104; i++) {
        frame[i] = 0;
    }
    
    // 2. حساب مكان النقطة في المصفوفة (عرض 13، طول 8)
    int index = (y * 13) + x;
    
    // 3. إضاءة النقطة المطلوبة إذا كانت الإحداثيات صحيحة
    if (index >= 0 && index < 104) {
        frame[index] = 1; // 1 تعني إضاءة كاملة
    }
    
    // 4. عرض الإطار على الشاشة
    matrix.draw(frame);
}

void setup() {
    matrix.begin();
    Bridge.begin(); // بدء تشغيل الجسر
    
    // تسجيل الدالة باسم "draw_point" لكي تتعرف عليها بايثون
    Bridge.provide("draw_point", draw_point); 
}

void loop() {
    // لا نحتاج لفعل شيء هنا، الدالة تعمل عند طلبها من بايثون
}
