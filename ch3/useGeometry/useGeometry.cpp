#include <iostream>
#include <cmath>

#include <Eigen/Core>
#include <Eigen/Geometry>

using namespace std;
using namespace Eigen;
#define toDegree  180 / M_PI
#define toRad  M_PI / 180

// 本程序演示了 Eigen 几何模块的使用方法

int main(int argc, char **argv) {

  // Eigen/Geometry 模块提供了各种旋转和平移的表示
  // 3D 旋转矩阵直接使用 Matrix3d 或 Matrix3f
  Matrix3d rotation_matrix = Matrix3d::Identity();
  // 旋转向量使用 AngleAxis, 它底层不直接是Matrix，但运算可以当作矩阵（因为重载了运算符）
  AngleAxisd rotation_vector(M_PI / 4, Vector3d(0, 0, 1));     //沿 Z 轴旋转 45 度
  cout.precision(6);
  // // cout << "rotation vector = \n" << rotation_vector.transpose() << endl;
  cout << "轴角使用.matrix()转换成旋转矩阵 =\n" << rotation_vector.matrix() << endl;   //用matrix()转换成矩阵
  cout << "轴角使用.toRotationMatrix()转换成旋转矩阵 =\n" << rotation_vector.toRotationMatrix() << endl;   //用toRotationMatrix()转换成矩阵

  // 也可以直接赋值
  // 1、轴角转成旋转矩阵 方法1
  rotation_matrix = rotation_vector.matrix();
  cout << "轴角使用.matrix()转成旋转矩阵，赋值到旋转矩阵 =\n" << rotation_matrix << endl;
  // 2、轴角转成旋转矩阵 方法2
  rotation_matrix = rotation_vector.toRotationMatrix();
  cout << "轴角使用.toRotationMatrix()转成旋转矩阵，赋值到旋转矩阵 =\n" << rotation_matrix << endl;

  // 用 AngleAxis 可以进行坐标变换
  Vector3d v(1, 0, 0);
  Vector3d v_rotated = rotation_vector * v;
  cout << "(1,0,0) after rotation (by angle axis)绕着Z轴旋转45度 = " << v_rotated.transpose() << endl;
  // 或者用旋转矩阵
  v_rotated = rotation_matrix * v;
  cout << "(1,0,0) after rotation (by matrix)绕着Z轴旋转45度 = " << v_rotated.transpose() << endl;

  // 欧拉角: 可以将旋转矩阵直接转换成欧拉角
  // 3、旋转矩阵转成欧拉角
  Vector3d euler_angles = rotation_matrix.eulerAngles(2, 1, 0); // ZYX顺序，即yaw-pitch-roll顺序
  euler_angles = euler_angles.transpose();
  cout << "欧拉角yaw pitch roll = " << euler_angles.transpose() * toDegree << endl;

  // 欧氏变换矩阵使用 Eigen::Isometry
  // 虽然称为3d，实质上是4＊4的矩阵
  Isometry3d T = Isometry3d::Identity();
  T.rotate(rotation_vector); // 按照rotation_vector进行旋转
  T.pretranslate(Vector3d(10, 10, 10));                     // 把平移向量设成(1,3,4)
  cout << "Transform matrix = \n" << T.matrix() << endl;

  // 用变换矩阵进行坐标变换
  // 相当于R*v+t
  Vector3d v_transformed = T * v;
  cout << "v tranformed = " << v_transformed.transpose() << endl;

  // 对于仿射和射影变换，使用 Eigen::Affine3d 和 Eigen::Projective3d 即可，略

  // 四元数
  // 可以直接把AngleAxis赋值给四元数，反之亦然
  Quaterniond q = Quaterniond(rotation_vector);
  Quaternionf qf = Quaternionf(rotation_vector.cast<float>());

  // 构造四元数顺序 w x y z
  Quaterniond q1(1.0, 0, 0, 0);
  std::cout << "访问四元数q1的4个参数 " << q1.x() << " " << q1.y() << " " << q1.z() << " " << q1.w() << std::endl;
  // 请注意coeffs输出的顺序是(x,y,z,w),w为实部，前三者为虚部
  cout << "输出q.coeffs() = " << q.coeffs().transpose() << endl;

  // 也可以把旋转矩阵赋给它
  q = Quaterniond(rotation_matrix);
  cout << "quaternion from rotation matrix = " << q.coeffs().transpose() << endl;
  // 使用四元数旋转一个向量，使用重载的乘法即可
  v_rotated = q * v; // 注意数学上是qvq^{-1}
  cout << "q * (1,0,0) = " << v_rotated.transpose() << endl;
  // 用常规向量乘法表示，则应该如下计算
  cout << "should be equal to " << (q * Quaterniond(0, 1, 0, 0) * q.inverse()).coeffs().transpose() << endl;

  return 0;
}
