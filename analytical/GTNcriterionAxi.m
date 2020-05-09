function res = GTNcriterionAxi(T,f,q1,q2,q3)

crit = @(alpha,T,f,q1,q2,q3) (alpha^2)*(1 - T)^2 + 2*q1*f*cosh(0.5*q2*alpha*(1+2*T)) - 1 - q3*f^2;
res = fzero(@(x)crit(x,T,f,q1,q2,q3),1);

end