clear; clc;
[I,labels,I_test,labels_test] = readMNIST();
selected_digit = 3;

for digit=selected_digit
    indices = find(labels == digit);
    n = length(indices);
    [h,w] = size(I{1});
    X = zeros(h*w,n);
    for i=1:n
        A = I{indices(i)}; A = A'; A(A < 0) = 0; A(isinf(A)==1) = 0; A(isnan(A)==1) = 0;
        X(:,i) = A(:);
    end
    mu = sum(X,2)/n;
    C = (X-repmat(mu,[1 n]))*(X-repmat(mu,[1 n]))'/(n-1);
    C = (C+C')/2;
    [V,D] =eig(C);
    D = diag(D); D = D(h*w:-1:1);
    figure, plot(D);
    e1 = reshape(V(:,h*w),[h w]); e1 = (e1-min(e1(:)))/(max(e1(:))-min(e1(:)));
    figure, imshow(e1);
    e2 = reshape(V(:,h*w-1),[h w]); e2 = (e2-min(e2(:)))/(max(e2(:))-min(e2(:)));
    figure, imshow(e2);
end