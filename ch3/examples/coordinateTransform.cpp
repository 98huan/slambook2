#include <iostream>
#include <vector>
#include <algorithm>
#include <Eigen/Core>
#include <Eigen/Geometry>

using namespace std;
using namespace Eigen;

int main(int argc, char** argv) {
  // 根据题目描述的是：世界坐标系到相机坐标系的位姿 q_c_w
  Quaterniond q1(0.35, 0.2, 0.3, 0.1), q2(-0.5, 0.4, -0.1, 0.2);
  // 四元数归一化
  q1.normalize();
  q2.normalize();
  Vector3d t1(0.3, 0.1, 0.1), t2(-0.1, 0.5, 0.3);
  Vector3d p1(0.5, 0, 0.2);

  // zh解法：
  Eigen::Matrix4d T_1_w = Eigen::Matrix4d::Identity();
  Eigen::Matrix4d T_2_w = Eigen::Matrix4d::Identity();
  // block用法: .block<3, 3>(0, 0):从矩阵的第0行、第0列开始，截取一个3行×3列的子矩阵(块)
  T_1_w.block<3, 3>(0, 0) = q1.toRotationMatrix();
  T_1_w.block<3, 1>(0, 3) = t1;
  T_2_w.block<3, 3>(0, 0) = q2.toRotationMatrix();
  T_2_w.block<3, 1>(0, 3) = t2;
  Eigen::Matrix4d T_1_w_inverse = T_1_w.inverse();
  // 平移在不同坐标系是不一样的
  std::cout << "T_1_w_inverse xyz = " << T_1_w_inverse.block<3, 1>(0, 3).transpose() << std::endl;
  std::cout << "before T_1_w_inverse xyz = " << t1.transpose() << std::endl;

  Vector3d p_w_1 = (T_1_w.inverse() * Vector4d(p1.x(), p1.y(), p1.z(), 1.0)).head<3>();
  Vector3d p_r2 = (T_2_w * Vector4d(p_w_1.x(), p_w_1.y(), p_w_1.z(), 1.0)).head<3>();
  std::cout << "zh解法: " << p_r2.transpose() << endl;

  // 参考答案解法
  Isometry3d T1w(q1), T2w(q2);
  T1w.pretranslate(t1);
  T2w.pretranslate(t2);
  Vector3d p2 = T2w * T1w.inverse() * p1;
  cout << "例题参考答案: " << p2.transpose() << endl;
  return 0;
}