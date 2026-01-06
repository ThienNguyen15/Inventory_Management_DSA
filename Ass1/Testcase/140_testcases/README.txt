README:
- Copy file hiện thực của bạn vào đúng vị trí.
- Compile theo hướng dẫn trong mô tả.

Note:
- Open in terminal tại thư mục inital.
- Dòng sau để biên dịch chương trình:
g++ -g -I include -I src -std=c++17 src/main.cpp -o main
- Dòng sau để chạy chương trình:
./main

--------

Để kiểm thử điểm số bỏ qua lỗi segmentation fault, thực hiện thêm bước sau:

g++ grading.cpp -o grading
./grading

(Yêu cầu đã biên dịch được chương trình main)

--------

Thư mục Testcase bao gồm tổng 140 testcase - Nên chạy nếu đã pass XArrayList_Testcase và DLinkedList_Testcase.