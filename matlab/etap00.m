% Test niezależny od Arduino. Nie otwiera portu i nie zmienia firmware.
ver
t = 0:0.001:1;             % sekunda, odstęp 1 ms
f = 5;                     % częstotliwość w Hz
y = sin(2*pi*f*t);
assert(numel(y) == 1001);
figure('Name','Etap 00');
plot(t,y,'LineWidth',1.5);
grid on;
xlabel('Czas [s]');
ylabel('Amplituda');
title(sprintf('Sinusoida %g Hz',f));
drawnow;
disp("Dostępne porty szeregowe:");
disp(serialportlist("available"));
