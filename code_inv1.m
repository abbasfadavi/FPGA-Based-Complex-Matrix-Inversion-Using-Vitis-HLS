clc,clear
rng(0)
n = 32;
A = (2*rand(n,n) - 1) + (2*rand(n,n) - 1)*1j;
%%
N = size(A,1);
A_aug = complex(zeros(N, 2*N, 'single'));
A_aug(:,1:N) = A;
A_aug(:,N+1:end) = eye(N, 'single');
% Gauss-Jordan elimination
for i = 1:n
    pivot = 1/A_aug(i,i);
    for k = 1:2*N
        A_aug(i,k) = A_aug(i,k)*pivot;
    end
    for j = 1:N
        if j ~= i
            factor = A_aug(j,i);
            for k = 1:2*N
                A_aug(j,k) = A_aug(j,k) - factor * A_aug(i,k);  
            end 
        end
    end
end
invA = A_aug(:,N+1:end);
%%
Error = mean(abs(diag(A * invA - eye(n))))
%%
samp_freq = 100e6;
ts = 1/samp_freq;
