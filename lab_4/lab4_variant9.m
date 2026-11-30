clc
clear
close all

N = 31

x1 = [0 1 0 0 1]
y1 = [1 0 0 0 0]

x2 = [0 1 0 1 0]
y2 = [0 1 0 1 1]

gold1 = zeros(1, N)
gold2 = zeros(1, N)



for i = 1:N

    gold1(i) = xor(x1(5), y1(5))
    gold2(i) = xor(x2(5), y2(5))

    nx1 = xor(x1(4), x1(5))
    ny1 = xor(y1(2), y1(5))

    nx2 = xor(x2(4), x2(5))
    ny2 = xor(y2(2), y2(5))

    x1 = [nx1 x1(1:4)]
    y1 = [ny1 y1(1:4)]

    x2 = [nx2 x2(1:4)]
    y2 = [ny2 y2(1:4)]
end

disp('Первая последовательность')
disp(gold1)

disp('Вторая последовательность')
disp(gold2)
lag = 0:N-1

a = 2 * gold1 -1
b = 2 * gold2 -1



% Автокорреляция через autocorr

[R1, lag3]=autocorr(a, 'NumLags', 30)

figure
stem(lag3, R1)
title('Автокорреляция autocorr')

% График взаимной корреляции
[vz_cor, lag2] = xcorr(a,b)
C = vz_cor(lag2 >= 0 & lag2 < N) / N


figure
stem(lag, C)
title('Взаимная корреляция')
xlabel('Сдвиг')
ylabel('Корреляция')
grid on


% Автокорреляции двух последовательностей
[cor, lag1] = xcorr(a)
R = cor(lag1 >= 0 & lag1 < N) / N

[cor2, lag4] = xcorr(b)
R2 = cor2(lag4 >= 0 & lag4 < N) / N

T = table(lag', R', C')
disp(T)

% sigma = 0.2 или sigma = 0.6
noise = randn(size(a));
a02 = a + 3 * noise;
b02 = b + 3 * noise;
a06 = a + 2 * noise;
b06 = b + 2 * noise;

% Каждый чистый образец сравнивается со своей зашумлённой копией
[cor_a02, lag_noise] = xcorr(a, a02, 'coeff');
cor_b02 = xcorr(b, b02, 'coeff');
cor_a06 = xcorr(a, a06, 'coeff');
cor_b06 = xcorr(b, b06, 'coeff');
positive_lags = lag_noise >= 0 & lag_noise < N;
Ra02 = cor_a02(positive_lags);
Rb02 = cor_b02(positive_lags);
Ra06 = cor_a06(positive_lags);
Rb06 = cor_b06(positive_lags);

% Строки: без шума, sigma = 0.2, sigma = 0.6
curves_a = [R; Ra02; Ra06];
curves_b = [R2; Rb02; Rb06];
limits = [min([curves_a(:); curves_b(:)]) - 0.05, 1.05];
titles = {'Без шума', 'Шум: \sigma = 0.2', 'Шум: \sigma = 0.6'};

figure('Position', [50 100 1500 500])
for k = 1:3
    subplot(1, 3, k)
    plot(lag, curves_a(k, :), '-o')
    hold on
    plot(lag, curves_b(k, :), '-s')
    hold off
    title(titles{k})
    xlabel('Сдвиг')
    ylabel('нормализованная корреляция')
    legend('первая последовательность', 'вторая последовательность')
    xlim([0 N-1])
    ylim(limits)
    grid on
end

fprintf('\nКорреляция с эталоном при нулевом сдвиге:\n');
fprintf('                 Первая    Вторая\n');
fprintf('Без шума:        %.4f    %.4f\n', R(1), R2(1));
fprintf('Sigma 0.2:       %.4f    %.4f\n', Ra02(1), Rb02(1));
fprintf('Sigma 0.6:       %.4f    %.4f\n', Ra06(1), Rb06(1));
