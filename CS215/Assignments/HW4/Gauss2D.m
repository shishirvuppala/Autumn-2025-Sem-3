clear;
clc;
close all;

n = 10000;
mu1 = [1;1];
C1 = [9 0; 0 4];
mu2 = [1;1];
C2 = [9 1; 1 4];

%% to draw samples from the first Gaussian
%% since the cov. matrix is diagonal, we can independently sample x and y
sigx = sqrt(C1(1,1));
sigy = sqrt(C1(2,2));
x = mu1(1) + sigx*randn(n,1);
y = mu1(2) + sigy*randn(n,1);
figure, scatter(x,y);

%% to draw samples from the second Gaussian
B = chol(C2);
z = randn(n,2);
xy = z*B;
xy(:,1) = xy(:,1) + mu2(1);
xy(:,2) = xy(:,2) + mu2(2);
x = xy(:,1); y = xy(:,2);
figure,scatter(x,y);
[V,D] = eig(C2);
disp('minimum variance:')
V(:,1)
disp ('maximum variance:')
V(:,2)
