function dydt = ThomasonAxiTriaxImp(t,y,T)

f = y(3);
lambda = y(5);
W = y(4);

chi = ((6*f*lambda)/(pi*W))^(1/3);
%chim = 1/chi;
%cf = (1 - chi^2)*(0.1*((chim - 1)/W)^2 + 1.2*sqrt(chim));
%A = 1/cf;

dexx = 1;
deyy = 0;
df = (1-y(3))*(dexx + 2*deyy);
dW = (9/4)*(lambda/W)*(1 - (2/(pi*chi^2)))*(2./3)*dexx;
dlambda = lambda*dexx;

dydt = [dexx; ...
        deyy; ...
        df; ...
        dW; ...
        dlambda];
          
end